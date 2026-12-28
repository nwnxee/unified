#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CResRef.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWModuleCutScene_st)
#endif

struct NWModuleCutScene_st
{
    CResRef refName;
    uint32_t nID;

#ifdef NWN_CLASS_EXTENSION_NWModuleCutScene_st
    NWN_CLASS_EXTENSION_NWModuleCutScene_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWModuleCutScene_st)
#endif
