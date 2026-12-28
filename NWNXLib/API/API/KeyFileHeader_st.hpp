#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(KeyFileHeader_st)
#endif

struct KeyFileHeader_st
{
    uint32_t nFileType;
    uint32_t nFileVersion;
    uint32_t nResFiles;
    uint32_t nKeys;
    uint32_t nOffsetToFileTable;
    uint32_t nOffsetToKeyTable;
    uint32_t nBuildYear;
    uint32_t nBuildDay;
    char cOid[24];
    uint8_t pReserved[8];

#ifdef NWN_CLASS_EXTENSION_KeyFileHeader_st
    NWN_CLASS_EXTENSION_KeyFileHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(KeyFileHeader_st)
#endif
