#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSAreaGridPoint)
#endif

struct CNWSAreaGridPoint
{
    int32_t nX;
    int32_t nY;

#ifdef NWN_CLASS_EXTENSION_CNWSAreaGridPoint
    NWN_CLASS_EXTENSION_CNWSAreaGridPoint
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSAreaGridPoint)
#endif
