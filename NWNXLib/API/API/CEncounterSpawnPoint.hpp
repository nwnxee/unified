#pragma once
#include "nwn_api.hpp"

#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CEncounterSpawnPoint)
#endif

struct CEncounterSpawnPoint
{
    Vector m_vPosition;
    float m_fOrientation;

    CEncounterSpawnPoint()
    {
        m_vPosition.x = 0.0;
        m_vPosition.y = 0.0;
        m_vPosition.z = 0.0;
        m_fOrientation = 0.0;
    }

#ifdef NWN_CLASS_EXTENSION_CEncounterSpawnPoint
    NWN_CLASS_EXTENSION_CEncounterSpawnPoint
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CEncounterSpawnPoint)
#endif
