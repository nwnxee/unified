#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "CResRef.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CEncounterListEntry)
#endif

struct CEncounterListEntry
{
    CResRef m_cCreatureResRef;
    float m_fCR;
    float m_fCreaturePoints;
    BOOL m_bAlreadyUsed;
    BOOL m_bAlreadyChecked;
    BOOL m_bUnique;

    CEncounterListEntry()
    {
        m_cCreatureResRef = "";
        m_fCR = 0;
        m_fCreaturePoints = 0.0f;
        m_bUnique = false;
        m_bAlreadyUsed = false;
        m_bAlreadyChecked = false;
    }
    ~CEncounterListEntry() {}

#ifdef NWN_CLASS_EXTENSION_CEncounterListEntry
    NWN_CLASS_EXTENSION_CEncounterListEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CEncounterListEntry)
#endif
