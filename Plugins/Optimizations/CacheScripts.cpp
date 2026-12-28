#include "ScriptCache.hpp"

#include "API/CVirtualMachine.hpp"
#include "API/CScriptCompiler.hpp"
#include "API/CExoResMan.hpp"
#include "API/CExoKeyTable.hpp"
#include "API/CKeyTableEntry.hpp"
#include "API/CExoAliasList.hpp"
#include "API/CExoBase.hpp"
#include "API/DataBlock.hpp"

#include <chrono>
#include <cstring>
#include <sys/stat.h>

namespace Optimizations {

using namespace NWNXLib;
using namespace NWNXLib::API;

// Keyed by the lowercased resref, not a hash: a hash collision would run another script's code.
struct ScriptKey
{
    uint64_t lo = 0, hi = 0;
    bool operator==(const ScriptKey &o) const { return lo == o.lo && hi == o.hi; }
};

struct ScriptKeyHash
{
    size_t operator()(const ScriptKey &k) const { return k.lo * 0x9E3779B97F4A7C15ull ^ (k.hi + (k.lo >> 29)); }
};

struct CachedScript
{
    DataBlockRef code;
    ScriptKey source; // the resref ResMan served, which differs under SetResourceOverride()
    // Set when ResMan served a loose file: it can be overwritten in place with no ResMan event.
    std::string path;
    struct timespec mtime = {};
    off_t size = 0;
    ino_t inode = 0;
    std::chrono::steady_clock::time_point checked;
};

static constexpr uint32_t RESTABLE_DIRECTORY = 2;
static constexpr auto FILE_CHECK_INTERVAL = std::chrono::seconds(1);

static std::unordered_map<ScriptKey, CachedScript, ScriptKeyHash> s_CachedScripts;

static bool MakeKey(const char *sName, ScriptKey &key)
{
    if (!sName)
        return false;
    const size_t len = strnlen(sName, 17);
    if (len == 0 || len > 16)
        return false;
    char buf[16] = {};
    for (size_t i = 0; i < len; i++)
        buf[i] = (char)tolower((unsigned char)sName[i]);
    std::memcpy(&key.lo, buf, 8);
    std::memcpy(&key.hi, buf + 8, 8);
    return true;
}

static bool StatMatches(const CachedScript &entry)
{
    struct stat st;
    return stat(entry.path.c_str(), &st) == 0 &&
           st.st_mtim.tv_sec == entry.mtime.tv_sec && st.st_mtim.tv_nsec == entry.mtime.tv_nsec &&
           st.st_size == entry.size && st.st_ino == entry.inode;
}

// Records which loose file (if any) wins for this script, before reading it, so a write that
// lands in between shows up as a change on the next check rather than being missed.
static bool RecordSource(const CExoString &sScript, CachedScript &entry)
{
    CExoKeyTable *pTable = nullptr;
    CKeyTableEntry *pKey = nullptr;
    // GetKeyEntry applies resource overrides, as Get() does.
    if (!Globals::ExoResMan()->GetKeyEntry(CResRef(sScript), Constants::ResRefType::NCS, &pTable, &pKey, false) || !pTable || !pKey)
        return false;

    const CResRef &resRef = pKey->m_cResRef;
    if (!MakeKey(resRef.GetResRefStr(), entry.source))
        return false;

    if (pTable->m_nTableType != RESTABLE_DIRECTORY)
        return true;

    entry.path = Globals::ExoBase()->m_pcExoAliasList->ResolveFileName(pTable->m_sName + resRef.GetResRefStr(), Constants::ResRefType::NCS).CStr();
    struct stat st;
    if (entry.path.empty() || stat(entry.path.c_str(), &st) != 0)
        return false;
    entry.mtime = st.st_mtim;
    entry.size = st.st_size;
    entry.inode = st.st_ino;
    entry.checked = std::chrono::steady_clock::now();
    return true;
}

void CacheScripts() __attribute__((constructor));
void CacheScripts()
{
    if (Config::Get<bool>("CACHE_SCRIPTS", false))
    {
        LOG_INFO("Caching scripts");
        InstallScriptCacheInvalidation();

        static Hooks::Hook s_ReadScriptFile = Hooks::HookFunction(&CVirtualMachine::ReadScriptFile,
        +[](CVirtualMachine *pVirtualMachine, CExoString *psFileName, int32_t nScriptEventID) -> int32_t
        {
            ScriptKey key;
            if (!psFileName || !MakeKey(psFileName->CStr(), key))
                return s_ReadScriptFile->CallOriginal<int32_t>(pVirtualMachine, psFileName, nScriptEventID);

            pVirtualMachine->m_nRecursionLevel += 1;
            if (pVirtualMachine->m_nRecursionLevel >= 8)
            {
                --pVirtualMachine->m_nRecursionLevel;
                return -633;
            }

            const CExoString &sScript = *psFileName;
            auto &vmScript = pVirtualMachine->m_pVirtualMachineScript[pVirtualMachine->m_nRecursionLevel];

            auto cachedScript = s_CachedScripts.find(key);
            if (cachedScript != s_CachedScripts.end())
            {
                auto &entry = cachedScript->second;
                bool bValid = true;
                if (!entry.path.empty())
                {
                    const auto now = std::chrono::steady_clock::now();
                    if (now - entry.checked >= FILE_CHECK_INTERVAL)
                    {
                        entry.checked = now;
                        bValid = StatMatches(entry);
                    }
                }

                if (bValid)
                {
                    vmScript.m_sScriptName = sScript;
                    vmScript.m_nScriptEventID = nScriptEventID;
                    vmScript.m_sScriptChunk = "";
                    pVirtualMachine->InitializeScript(&vmScript, entry.code);
                    return 0;
                }
                s_CachedScripts.erase(cachedScript);
            }

            CachedScript entry;
            const bool bCacheable = RecordSource(sScript, entry);

            auto pVMFile = Globals::ExoResMan()->Get(sScript, pVirtualMachine->m_nResTypeCompiled);
            if (!pVMFile)
            {
                --pVirtualMachine->m_nRecursionLevel;
                return -634;
            }

            char *pScriptData = (char*)pVMFile->Data();
            uint32_t nScriptDataSize = pVMFile->Used();

            if (nScriptDataSize >= 13 &&
                pScriptData[0] == 'N' && pScriptData[1] == 'C' && pScriptData[2] == 'S' && pScriptData[3] == ' ' &&
                pScriptData[4] == 'V' && pScriptData[6] == '.' && pScriptData[8] == 'B')
            {
                int32_t nVersion = 0;
                if (pScriptData[5] >= '1' && pScriptData[5] <= '9')
                    nVersion += (pScriptData[5] - '0') * 10;
                if (pScriptData[7] >= '1' && pScriptData[7] <= '9')
                    nVersion += pScriptData[7] - '0';
                if (nVersion != 10)
                {
                    --pVirtualMachine->m_nRecursionLevel;
                    return -635;
                }

                pScriptData += 13;
                nScriptDataSize -= 13;

                DataBlockRef pScriptDataBlock = std::make_shared<DataBlock>();
                pScriptDataBlock->Append(pScriptData, nScriptDataSize);
                if (bCacheable)
                {
                    entry.code = pScriptDataBlock;
                    s_CachedScripts[key] = std::move(entry);
                }

                vmScript.m_sScriptName = sScript;
                vmScript.m_nScriptEventID = nScriptEventID;
                vmScript.m_sScriptChunk = "";
                pVirtualMachine->InitializeScript(&vmScript, pScriptDataBlock);
                return 0;
            }

            --pVirtualMachine->m_nRecursionLevel;
            return -635;
        }, Hooks::Order::Final);
    }
}

void FlushScriptCache()
{
    s_CachedScripts.clear();
}

void FlushScriptCacheEntry(const char *sName)
{
    if (s_CachedScripts.empty())
        return;

    // A compiler may be given "alias:name" or a path; the resref is the last part without extension.
    std::string name = sName ? sName : "";
    if (auto slash = name.find_last_of("/:"); slash != std::string::npos)
        name.erase(0, slash + 1);
    if (auto dot = name.find('.'); dot != std::string::npos)
        name.erase(dot);

    ScriptKey key;
    if (!MakeKey(name.c_str(), key))
    {
        s_CachedScripts.clear();
        return;
    }

    // Also drops scripts overridden to this name. Rare (a compile), so a scan is fine.
    for (auto it = s_CachedScripts.begin(); it != s_CachedScripts.end();)
    {
        if (it->first == key || it->second.source == key)
            it = s_CachedScripts.erase(it);
        else
            ++it;
    }
}

// No nwscript export, call it manually.
extern "C" ArgumentStack FlushCachedScripts(ArgumentStack&& args)
{
    const auto script = args.extract<std::string>();

    if (script.empty())
        FlushScriptCache();
    else
        FlushScriptCacheEntry(script.c_str());

    return {};
}

}
