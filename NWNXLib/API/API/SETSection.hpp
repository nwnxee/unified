#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

struct SETEntry;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(SETSection)
#endif

struct SETSection
{
    CExoString m_sSection;
    SETEntry * m_pEntry;
    uint32_t m_nNumEntries;

#ifdef NWN_CLASS_EXTENSION_SETSection
    NWN_CLASS_EXTENSION_SETSection
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(SETSection)
#endif
