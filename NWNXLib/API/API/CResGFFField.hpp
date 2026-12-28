#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResGFFField)
#endif

struct CResGFFField
{
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;

#ifdef NWN_CLASS_EXTENSION_CResGFFField
    NWN_CLASS_EXTENSION_CResGFFField
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResGFFField)
#endif
