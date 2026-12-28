#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptCompilerKeyWordEntry)
#endif

struct CScriptCompilerKeyWordEntry
{
    CExoString m_sAlphanumericName;
    uint32_t m_nHashValue;
    uint32_t m_nNameLength;
    int32_t m_nTokenToTranslate;

    CScriptCompilerKeyWordEntry()
    {
        m_sAlphanumericName = "";
        m_nHashValue = 0;
        m_nNameLength = 0;
        m_nTokenToTranslate = 0;
    }

#ifdef NWN_CLASS_EXTENSION_CScriptCompilerKeyWordEntry
    NWN_CLASS_EXTENSION_CScriptCompilerKeyWordEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptCompilerKeyWordEntry)
#endif
