#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(BiffFileVarResEntryE1_st)
#endif

struct BiffFileVarResEntryE1_st
{
    uint32_t nID;
    uint32_t nOffset;
    uint32_t nSize;
    uint32_t nType;
    uint32_t nCompressionType;
    uint32_t nUncompressedSize;

#ifdef NWN_CLASS_EXTENSION_BiffFileVarResEntryE1_st
    NWN_CLASS_EXTENSION_BiffFileVarResEntryE1_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(BiffFileVarResEntryE1_st)
#endif
