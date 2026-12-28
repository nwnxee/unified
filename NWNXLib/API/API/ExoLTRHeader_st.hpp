#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(ExoLTRHeader_st)
#endif

struct ExoLTRHeader_st
{
    uint32_t m_nType;
    uint32_t m_nVersion;
    uint8_t m_nNumLetters;

#ifdef NWN_CLASS_EXTENSION_ExoLTRHeader_st
    NWN_CLASS_EXTENSION_ExoLTRHeader_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(ExoLTRHeader_st)
#endif
