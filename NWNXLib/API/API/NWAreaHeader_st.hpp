#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWAreaHeader_st)
#endif

struct NWAreaHeader_st
{
    int32_t nAreaID;
    int32_t nCreatorID;
    uint32_t nVersion;

#ifdef NWN_CLASS_EXTENSION_NWAreaHeader_st
    NWN_CLASS_EXTENSION_NWAreaHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWAreaHeader_st)
#endif
