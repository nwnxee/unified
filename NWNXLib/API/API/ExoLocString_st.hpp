#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(ExoLocString_st)
#endif

struct ExoLocString_st
{
    int32_t nID;
    CExoString sString;

#ifdef NWN_CLASS_EXTENSION_ExoLocString_st
    NWN_CLASS_EXTENSION_ExoLocString_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(ExoLocString_st)
#endif
