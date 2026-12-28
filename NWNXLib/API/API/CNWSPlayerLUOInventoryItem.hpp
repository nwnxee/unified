#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPlayerLUOInventoryItem)
#endif

struct CNWSPlayerLUOInventoryItem
{
    OBJECT_ID oidObject;
    uint8_t xPos;
    uint8_t yPos;
    uint32_t nStackSize;
    uint32_t nCost;

#ifdef NWN_CLASS_EXTENSION_CNWSPlayerLUOInventoryItem
    NWN_CLASS_EXTENSION_CNWSPlayerLUOInventoryItem
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPlayerLUOInventoryItem)
#endif
