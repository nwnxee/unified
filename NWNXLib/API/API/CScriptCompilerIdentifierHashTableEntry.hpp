#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptCompilerIdentifierHashTableEntry)
#endif

struct CScriptCompilerIdentifierHashTableEntry
{
    uint32_t m_nHashValue;
    uint32_t m_nIdentifierType;
    uint32_t m_nIdentifierIndex;

    CScriptCompilerIdentifierHashTableEntry()
    {
        m_nHashValue = 0;
        m_nIdentifierType = 0;
        m_nIdentifierIndex = 0;
    }

#ifdef NWN_CLASS_EXTENSION_CScriptCompilerIdentifierHashTableEntry
    NWN_CLASS_EXTENSION_CScriptCompilerIdentifierHashTableEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptCompilerIdentifierHashTableEntry)
#endif
