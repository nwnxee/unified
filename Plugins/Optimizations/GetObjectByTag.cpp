#include "nwnx.hpp"
#include "API/CAppManager.hpp"
#include "API/CServerExoApp.hpp"
#include "API/CGameObjectArray.hpp"
#include "API/CNWSModule.hpp"
#include "API/CNWSObject.hpp"
#include "tsl/robin_map.h"
#include <algorithm>
#include <string_view>

namespace Optimizations
{

using namespace NWNXLib;
using namespace NWNXLib::API;
using namespace NWNXLib::API::Constants;

// Replaces the module's tag lookup table (one sorted array of every tagged object) with a hash map of tag -> bucket.
//
// The results must match the stock table exactly:
// - Tags are compared case-sensitively on their first 64 characters (CNWSTagNode::m_szTag).
// - A new object goes in front of the objects that already have its tag, so GetObjectByTag(sTag, 0) returns the
//   most recently added object, and SetTag() (a remove and an add) moves an object to the front.
// Each bucket is kept oldest first, so adding is a push_back and stock ordinal n is bucket[size - 1 - n].

static constexpr uint32_t MAX_TAG_LENGTH = 64;

// The table key: the tag's first 64 characters, viewed in place so lookups don't allocate.
static std::string_view TableKey(const CExoString& sTag)
{
    return {sTag.CStr(), std::min(sTag.GetLength(), MAX_TAG_LENGTH)};
}

struct TagHash
{
    using is_transparent = void;
    size_t operator()(std::string_view s) const { return std::hash<std::string_view>{}(s); }
    size_t operator()(const CExoString& s) const { return (*this)(std::string_view(s.CStr(), s.GetLength())); }
};

struct TagEqual
{
    using is_transparent = void;
    static std::string_view View(std::string_view s) { return s; }
    static std::string_view View(const CExoString& s) { return {s.CStr(), s.GetLength()}; }
    template <typename A, typename B>
    bool operator()(const A& a, const B& b) const { return View(a) == View(b); }
};

static tsl::robin_pg_map<CExoString, std::vector<OBJECT_ID>, TagHash, TagEqual> s_lookupTable;
static Hooks::Hook s_loadModuleStartHook;

// Untagged objects can be most of the table, so they get a list with cheap removal: removed slots are
// left as holes and compacted later, keeping the oldest first order.
struct UntaggedList
{
    struct Where { uint32_t newest; uint32_t copies; };

    std::vector<OBJECT_ID> slots;
    tsl::robin_map<OBJECT_ID, Where> where;
    size_t holes = 0;

    void Add(OBJECT_ID oid)
    {
        auto& w = where[oid];
        w.newest = slots.size();
        w.copies++;
        slots.push_back(oid);
    }

    bool Remove(OBJECT_ID oid)
    {
        auto it = where.find(oid);
        if (it == where.end())
            return false;

        const uint32_t pos = it->second.newest;
        slots[pos] = OBJECT_INVALID;
        holes++;
        if (--it.value().copies == 0)
            where.erase(it);
        else
            it.value().newest = std::find(slots.rbegin() + (slots.size() - pos), slots.rend(), oid).base() - slots.begin() - 1;

        if (holes > 1024 && holes * 2 > slots.size())
            Compact();
        return true;
    }

    void Compact()
    {
        slots.erase(std::remove(slots.begin(), slots.end(), OBJECT_INVALID), slots.end());
        holes = 0;
        for (uint32_t i = 0; i < slots.size(); i++)
            where[slots[i]].newest = i;
    }

    void Clear()
    {
        slots.clear();
        where.clear();
        holes = 0;
    }
};
static UntaggedList s_untagged;

static BOOL AddObjectToLookupTable(CNWSModule*, CExoString sTag, OBJECT_ID oidObject)
{
    if (sTag.IsEmpty())
    {
        s_untagged.Add(oidObject);
        return true;
    }

    const auto key = TableKey(sTag);
    auto iter = s_lookupTable.find(key);
    if (iter == std::end(s_lookupTable))
        iter = s_lookupTable.emplace(sTag.GetLength() > MAX_TAG_LENGTH ? CExoString(key.data(), key.size()) : std::move(sTag),
                                     std::vector<OBJECT_ID>{}).first;
    iter.value().push_back(oidObject);
    return true;
}

static BOOL RemoveObjectFromLookupTable(CNWSModule*, CExoString sTag, OBJECT_ID oidObject)
{
    if (sTag.IsEmpty())
        return s_untagged.Remove(oidObject);

    if (auto iter = s_lookupTable.find(TableKey(sTag)); iter != std::end(s_lookupTable))
    {
        std::vector<OBJECT_ID>& bucket = iter.value();
        // Search from the newest end: stock removes the first match in its (newest first) order.
        if (auto found = std::find(bucket.rbegin(), bucket.rend(), oidObject); found != bucket.rend())
        {
            bucket.erase(std::next(found).base());
            if (bucket.empty())
                s_lookupTable.erase(iter);
            return true;
        }
    }

    return false;
}

static OBJECT_ID FindObjectByTagOrdinal(CNWSModule*, const CExoString& sTag, uint32_t nNth)
{
    if (sTag.IsEmpty())
        return OBJECT_INVALID;

    if (auto iter = s_lookupTable.find(TableKey(sTag)); iter != std::end(s_lookupTable))
    {
        const std::vector<OBJECT_ID>& bucket = iter->second;
        return nNth < bucket.size() ? bucket[bucket.size() - 1 - nNth] : OBJECT_INVALID;
    }

    return OBJECT_INVALID;
}

static OBJECT_ID FindNthOfType(const std::vector<OBJECT_ID>& bucket, int32_t nObjectType, uint32_t nNth)
{
    for (auto it = bucket.rbegin(); it != bucket.rend(); ++it)
    {
        if (*it == OBJECT_INVALID)
            continue;
        if (CGameObject* obj = Utils::GetGameObject(*it); obj && obj->m_nObjectType == nObjectType)
        {
            if (nNth-- == 0)
                return *it;
        }
    }
    return OBJECT_INVALID;
}

// Used by the game to find waypoint and transition targets. Stock has no empty tag check here, so neither do we.
static OBJECT_ID FindObjectByTagTypeOrdinal(CNWSModule*, const CExoString& sTag, int32_t nObjectType, uint32_t nNth)
{
    if (sTag.IsEmpty())
        return FindNthOfType(s_untagged.slots, nObjectType, nNth);

    if (auto iter = s_lookupTable.find(TableKey(sTag)); iter != std::end(s_lookupTable))
        return FindNthOfType(iter->second, nObjectType, nNth);

    return OBJECT_INVALID;
}

// A new module starts with an empty table.
static uint32_t LoadModuleStart(CNWSModule* pModule, CExoString sModuleName, BOOL bIsSaveGame, int32_t nSourceType,
                                const NWSync::Advertisement& nwsyncModuleSourceAdvert)
{
    s_lookupTable.clear();
    s_untagged.Clear();
    return s_loadModuleStartHook->CallOriginal<uint32_t>(pModule, sModuleName, bIsSaveGame, nSourceType, nwsyncModuleSourceAdvert);
}

void GetObjectByTag() __attribute__((constructor));
void GetObjectByTag()
{
    if (!Config::Get<bool>("GET_OBJECT_BY_TAG", false))
        return;

    LOG_INFO("Using a hash map for the tag lookup table");
    s_loadModuleStartHook = Hooks::HookFunction(&CNWSModule::LoadModuleStart, &LoadModuleStart, Hooks::Order::Earliest);
    static Hooks::Hook s_addHook = Hooks::HookFunction(&CNWSModule::AddObjectToLookupTable, &AddObjectToLookupTable, Hooks::Order::Final);
    static Hooks::Hook s_removeHook = Hooks::HookFunction(&CNWSModule::RemoveObjectFromLookupTable, &RemoveObjectFromLookupTable, Hooks::Order::Final);
    static Hooks::Hook s_findHook = Hooks::HookFunction(&CNWSModule::FindObjectByTagOrdinal, &FindObjectByTagOrdinal, Hooks::Order::Final);
    static Hooks::Hook s_findTypeHook = Hooks::HookFunction(&CNWSModule::FindObjectByTagTypeOrdinal, &FindObjectByTagTypeOrdinal, Hooks::Order::Final);
}

}
