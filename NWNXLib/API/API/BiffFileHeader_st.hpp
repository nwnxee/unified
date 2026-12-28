#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(BiffFileHeader_st)
#endif

struct BiffFileHeader_st
{
    uint32_t nFileType;
    uint32_t nFileVersion;
    uint32_t nNumVariableResources;
    uint32_t nNumFixedResources;
    uint32_t nTableOffset;
    char cOid[24];
    uint8_t pReserved[8];

#ifdef NWN_CLASS_EXTENSION_BiffFileHeader_st
    NWN_CLASS_EXTENSION_BiffFileHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(BiffFileHeader_st)
#endif
