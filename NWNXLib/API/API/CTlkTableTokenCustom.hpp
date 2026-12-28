#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CTlkTableTokenCustom)
#endif

struct CTlkTableTokenCustom
{
    uint32_t m_nNumber;
    CExoString m_sValue;

#ifdef NWN_CLASS_EXTENSION_CTlkTableTokenCustom
    NWN_CLASS_EXTENSION_CTlkTableTokenCustom
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CTlkTableTokenCustom)
#endif
