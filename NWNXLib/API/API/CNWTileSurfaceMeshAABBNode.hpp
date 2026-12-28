#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWTileSurfaceMeshAABBNode)
#endif

struct CNWTileSurfaceMeshAABBNode
{
    Vector vBoundBoxMin;
    Vector vBoundBoxMax;
    int32_t nTriangleId;
    int32_t nTriangleList;
    int32_t nDirection;
    CNWTileSurfaceMeshAABBNode * pLeft;
    CNWTileSurfaceMeshAABBNode * pRight;

    CNWTileSurfaceMeshAABBNode()
    {
        pLeft = nullptr;
        pRight = nullptr;
        nTriangleId = -1;
        nTriangleList = 4;
        nDirection=0;
    }
    ~CNWTileSurfaceMeshAABBNode()
    {
        delete pLeft;
        delete pRight;
    }

#ifdef NWN_CLASS_EXTENSION_CNWTileSurfaceMeshAABBNode
    NWN_CLASS_EXTENSION_CNWTileSurfaceMeshAABBNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWTileSurfaceMeshAABBNode)
#endif
