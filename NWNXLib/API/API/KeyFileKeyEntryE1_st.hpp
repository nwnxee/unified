#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "RESREF.hpp"
#include "RESTYPE.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(KeyFileKeyEntryE1_st)
#endif

struct KeyFileKeyEntryE1_st
{
    RESREF resRef;
    RESTYPE nType;
    uint32_t nID;
    uint8_t sSha1[20];

#ifdef NWN_CLASS_EXTENSION_KeyFileKeyEntryE1_st
    NWN_CLASS_EXTENSION_KeyFileKeyEntryE1_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(KeyFileKeyEntryE1_st)
#endif
