#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Exo2DAHeader_st)
#endif

struct Exo2DAHeader_st
{
    uint32_t nType;
    uint32_t nVersion;

#ifdef NWN_CLASS_EXTENSION_Exo2DAHeader_st
    NWN_CLASS_EXTENSION_Exo2DAHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Exo2DAHeader_st)
#endif
