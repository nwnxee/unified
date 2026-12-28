#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptCompilerStructureEntry)
#endif

struct CScriptCompilerStructureEntry
{
    CExoString m_psName;
    int32_t m_nFieldStart;
    int32_t m_nFieldEnd;
    int32_t m_nByteSize;

    CScriptCompilerStructureEntry()
    {
        m_nFieldStart = 0;
        m_nFieldEnd = 0;
        m_nByteSize = 0;
    }

#ifdef NWN_CLASS_EXTENSION_CScriptCompilerStructureEntry
    NWN_CLASS_EXTENSION_CScriptCompilerStructureEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptCompilerStructureEntry)
#endif
