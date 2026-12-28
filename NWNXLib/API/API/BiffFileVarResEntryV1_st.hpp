#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(BiffFileVarResEntryV1_st)
#endif

struct BiffFileVarResEntryV1_st
{
    uint32_t nID;
    uint32_t nOffset;
    uint32_t nSize;
    uint32_t nType;

#ifdef NWN_CLASS_EXTENSION_BiffFileVarResEntryV1_st
    NWN_CLASS_EXTENSION_BiffFileVarResEntryV1_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(BiffFileVarResEntryV1_st)
#endif
