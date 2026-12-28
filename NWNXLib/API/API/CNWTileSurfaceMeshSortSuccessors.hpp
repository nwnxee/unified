#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWTileSurfaceMeshSortSuccessors)
#endif

struct CNWTileSurfaceMeshSortSuccessors
{
    int32_t nPathLevel;
    float fEstimateDistance;

#ifdef NWN_CLASS_EXTENSION_CNWTileSurfaceMeshSortSuccessors
    NWN_CLASS_EXTENSION_CNWTileSurfaceMeshSortSuccessors
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWTileSurfaceMeshSortSuccessors)
#endif
