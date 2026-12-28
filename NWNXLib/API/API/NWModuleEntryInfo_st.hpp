#pragma once
#include "nwn_api.hpp"

#include "CResRef.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWModuleEntryInfo_st)
#endif

struct NWModuleEntryInfo_st
{
    CResRef refArea;
    float nX;
    float nY;
    float nZ;
    float fDirX;
    float fDirY;

#ifdef NWN_CLASS_EXTENSION_NWModuleEntryInfo_st
    NWN_CLASS_EXTENSION_NWModuleEntryInfo_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWModuleEntryInfo_st)
#endif
