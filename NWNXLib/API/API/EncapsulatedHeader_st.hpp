#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(EncapsulatedHeader_st)
#endif

struct EncapsulatedHeader_st
{
    uint32_t nFileType;
    uint32_t nFileVersion;
    uint32_t nNumLanguages;
    uint32_t nLocalizedStringSize;
    uint32_t nEntries;
    uint32_t nOffsetToLocalizedString;
    uint32_t nOffsetToKeyList;
    uint32_t nOffsetToResourceList;
    uint32_t nBuildYear;
    uint32_t nBuildDay;
    uint32_t nDescriptionStringRef;
    union
    {
        struct
        {
            uint8_t pMD5[16];
            uint8_t pUnused[100];
        } V1;
        struct
        {
            char cOid[24];
            uint8_t pUnused[92];
        } E1;
    };

#ifdef NWN_CLASS_EXTENSION_EncapsulatedHeader_st
    NWN_CLASS_EXTENSION_EncapsulatedHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(EncapsulatedHeader_st)
#endif
