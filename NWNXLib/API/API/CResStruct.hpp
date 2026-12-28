#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResStruct)
#endif

struct CResStruct
{
    uint32_t m_nStructIndex;

#ifdef NWN_CLASS_EXTENSION_CResStruct
    NWN_CLASS_EXTENSION_CResStruct
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResStruct)
#endif
