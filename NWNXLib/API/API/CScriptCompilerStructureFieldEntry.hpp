#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptCompilerStructureFieldEntry)
#endif

struct CScriptCompilerStructureFieldEntry
{
    uint8_t m_pchType;
    CExoString m_psStructureName;
    CExoString m_psVarName;
    int32_t m_nLocation;

    CScriptCompilerStructureFieldEntry()
    {
        m_pchType = 0;
        m_nLocation = 0;
    }

#ifdef NWN_CLASS_EXTENSION_CScriptCompilerStructureFieldEntry
    NWN_CLASS_EXTENSION_CScriptCompilerStructureFieldEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptCompilerStructureFieldEntry)
#endif
