#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "RESREF.hpp"
#include "RESTYPE.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(EncapsulatedKeyListEntryE1_st)
#endif

struct EncapsulatedKeyListEntryE1_st
{
    RESREF resRef;
    uint32_t nID;
    RESTYPE nType;
    uint16_t unused;
    uint8_t sSha1[20];

#ifdef NWN_CLASS_EXTENSION_EncapsulatedKeyListEntryE1_st
    NWN_CLASS_EXTENSION_EncapsulatedKeyListEntryE1_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(EncapsulatedKeyListEntryE1_st)
#endif
