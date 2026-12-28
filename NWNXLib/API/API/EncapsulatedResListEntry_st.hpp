#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(EncapsulatedResListEntry_st)
#endif

struct EncapsulatedResListEntry_st
{
    uint32_t nOffsetToResource;
    uint32_t nResourceSize;

#ifdef NWN_CLASS_EXTENSION_EncapsulatedResListEntry_st
    NWN_CLASS_EXTENSION_EncapsulatedResListEntry_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(EncapsulatedResListEntry_st)
#endif
