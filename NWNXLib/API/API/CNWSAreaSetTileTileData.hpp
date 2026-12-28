#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSAreaSetTileTileData)
#endif

struct CNWSAreaSetTileTileData
{
    uint16_t nIndex;
    int32_t nTileID;
    uint8_t nOrientation;
    uint8_t nHeight;
    BOOL bAnimLoop1;
    BOOL bAnimLoop2;
    BOOL bAnimLoop3;

#ifdef NWN_CLASS_EXTENSION_CNWSAreaSetTileTileData
    NWN_CLASS_EXTENSION_CNWSAreaSetTileTileData
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSAreaSetTileTileData)
#endif
