#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPlayerLUOSortedObjectList)
#endif

struct CNWSPlayerLUOSortedObjectList
{
    OBJECT_ID oidObject;
    float fDistanceToPlayer;
    uint32_t nCategory;

    CNWSPlayerLUOSortedObjectList()
    {
        oidObject = 0x7f000000; fDistanceToPlayer = 0.0f; nCategory = 0;
    }

#ifdef NWN_CLASS_EXTENSION_CNWSPlayerLUOSortedObjectList
    NWN_CLASS_EXTENSION_CNWSPlayerLUOSortedObjectList
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPlayerLUOSortedObjectList)
#endif
