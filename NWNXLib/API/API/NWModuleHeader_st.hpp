#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWModuleHeader_st)
#endif

struct NWModuleHeader_st
{
    char pModuleID[32];
    int32_t nModuleCreatorID;
    uint32_t nModuleVersion;

#ifdef NWN_CLASS_EXTENSION_NWModuleHeader_st
    NWN_CLASS_EXTENSION_NWModuleHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWModuleHeader_st)
#endif
