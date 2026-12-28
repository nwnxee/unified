#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(EncapsulatedResListEntryE1_st)
#endif

struct EncapsulatedResListEntryE1_st
{
    uint32_t nOffsetToResource;
    uint32_t nResourceSize;
    uint32_t nCompressionType;
    uint32_t nUncompressedSize;

#ifdef NWN_CLASS_EXTENSION_EncapsulatedResListEntryE1_st
    NWN_CLASS_EXTENSION_EncapsulatedResListEntryE1_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(EncapsulatedResListEntryE1_st)
#endif
