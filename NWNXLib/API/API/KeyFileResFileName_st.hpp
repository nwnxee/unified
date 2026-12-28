#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(KeyFileResFileName_st)
#endif

struct KeyFileResFileName_st
{
    uint32_t nFileSize;
    uint32_t nFileNameOffset;
    uint16_t nFileNameSize;
    uint16_t bDrives;

#ifdef NWN_CLASS_EXTENSION_KeyFileResFileName_st
    NWN_CLASS_EXTENSION_KeyFileResFileName_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(KeyFileResFileName_st)
#endif
