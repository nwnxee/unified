#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWTileSurfaceMeshHashTableEntry)
#endif

struct CNWTileSurfaceMeshHashTableEntry
{
    int32_t m_nBestTriangle;
    int32_t m_nRecentTriangle;
    float m_fBestAttemptedDepth;
    float m_fRecentAttemptedDepth;

    static const int32_t HASH_TABLE_SIZE;
    static const int32_t HASH_TABLE_MASK;

    CNWTileSurfaceMeshHashTableEntry();
    float Fetch(int32_t nTriangle);
    void Store(int32_t nTriangle, float fDepth);

#ifdef NWN_CLASS_EXTENSION_CNWTileSurfaceMeshHashTableEntry
    NWN_CLASS_EXTENSION_CNWTileSurfaceMeshHashTableEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWTileSurfaceMeshHashTableEntry)
#endif
