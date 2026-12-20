#include "ScriptCache.hpp"

#include "API/CExoKeyTable.hpp"
#include "API/CExoResMan.hpp"
#include "API/CScriptCompiler.hpp"

namespace Optimizations {

using namespace NWNXLib;
using namespace NWNXLib::API;

static void FlushAll()
{
    FlushScriptCache();
    FlushScriptChunkCache();
}

void InstallScriptCacheInvalidation()
{
    static bool s_installed = false;
    if (s_installed)
        return;
    s_installed = true;

    // Covers Add/Remove/Update of directories, haks, the module, NWSync manifests and key files,
    // including NWNX_Util's and NWNX_Resources' calls and the NWNX_Compiler output folders.
    static Hooks::Hook s_AddKeyTable = Hooks::HookFunction(&CExoResMan::AddKeyTable,
    +[](CExoResMan *pThis, uint32_t nPriority, const CExoString &sName, uint32_t nTableType, BOOL bDetectChanges, const ResourceAccessCheckFn accessCheck) -> BOOL
    {
        auto ret = s_AddKeyTable->CallOriginal<BOOL>(pThis, nPriority, sName, nTableType, bDetectChanges, accessCheck);
        FlushAll();
        return ret;
    }, Hooks::Order::Late);

    static Hooks::Hook s_RemoveKeyTable = Hooks::HookFunction(&CExoResMan::RemoveKeyTable,
    +[](CExoResMan *pThis, const CExoString &sName, uint32_t nTableType, BOOL bEmitWarningOnFailure) -> BOOL
    {
        auto ret = s_RemoveKeyTable->CallOriginal<BOOL>(pThis, sName, nTableType, bEmitWarningOnFailure);
        FlushAll();
        return ret;
    }, Hooks::Order::Late);

    static Hooks::Hook s_UpdateKeyTable = Hooks::HookFunction(&CExoResMan::UpdateKeyTable,
    +[](CExoResMan *pThis, const CExoString &sName, uint32_t nTableType) -> BOOL
    {
        auto ret = s_UpdateKeyTable->CallOriginal<BOOL>(pThis, sName, nTableType);
        FlushAll();
        return ret;
    }, Hooks::Order::Late);

    // ResMan rebuilds a change-detecting folder (development/, NWNX:) when files appear or vanish in it.
    static Hooks::Hook s_RebuildTable = Hooks::HookFunction(&CExoKeyTable::RebuildTable,
    +[](CExoKeyTable *pThis) -> void
    {
        s_RebuildTable->CallOriginal<void>(pThis);
        FlushAll();
    }, Hooks::Order::Late);

    // SetResourceOverride() and NWNX_Util_SetResourceOverride().
    static Hooks::Hook s_AddOverride = Hooks::HookFunction(&CExoResMan::AddOverride,
    +[](CExoResMan *pThis, const CResRef &oldName, const CResRef &newName, RESTYPE nType) -> void
    {
        s_AddOverride->CallOriginal<void>(pThis, oldName, newName, nType);
        if (nType == Constants::ResRefType::NCS)
            FlushScriptCache();
        else if (nType == Constants::ResRefType::NSS)
            FlushScriptChunkCache();
    }, Hooks::Order::Late);

    static Hooks::Hook s_RemoveOverride = Hooks::HookFunction(&CExoResMan::RemoveOverride,
    +[](CExoResMan *pThis, const CResRef &name, RESTYPE nType) -> void
    {
        s_RemoveOverride->CallOriginal<void>(pThis, name, nType);
        if (nType == Constants::ResRefType::NCS)
            FlushScriptCache();
        else if (nType == Constants::ResRefType::NSS)
            FlushScriptChunkCache();
    }, Hooks::Order::Late);

    static Hooks::Hook s_ClearOverrides = Hooks::HookFunction(&CExoResMan::ClearOverrides,
    +[](CExoResMan *pThis) -> void
    {
        s_ClearOverrides->CallOriginal<void>(pThis);
        FlushAll();
    }, Hooks::Order::Late);

    // NWNX_Util_AddScript, NWNX_Compiler and .NET compiles rewrite an .ncs in place, which no
    // folder change detection sees.
    static Hooks::Hook s_WriteFinalCodeToFile = Hooks::HookFunction(&CScriptCompiler::WriteFinalCodeToFile,
    +[](CScriptCompiler *pThis, const CExoString &sFileName) -> int32_t
    {
        auto ret = s_WriteFinalCodeToFile->CallOriginal<int32_t>(pThis, sFileName);
        FlushScriptCacheEntry(sFileName.CStr());
        return ret;
    }, Hooks::Order::Late);
}

}
