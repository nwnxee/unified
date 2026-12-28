#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CNWCreatureStatsUpdate.hpp"
#include "OBJECT_ID.hpp"

struct CNWSPlayer;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPlayerCharSheetGUI)
#endif

struct CNWSPlayerCharSheetGUI
{
    OBJECT_ID m_oidCreatureDisplayed;
    char m_nActivePanel;
    CNWCreatureStatsUpdate * m_pLastStatsUpdate;
    BOOL m_bForceInitialCharSheetUpdate;

    CNWSPlayerCharSheetGUI()
    {
        m_oidCreatureDisplayed = 0x7f000000;
        m_pLastStatsUpdate = new CNWCreatureStatsUpdate();
        m_nActivePanel = -1;
        m_bForceInitialCharSheetUpdate = true;
    }
    ~CNWSPlayerCharSheetGUI()
    {
        if (m_pLastStatsUpdate)
        {
            delete m_pLastStatsUpdate;
        }
    }
    uint32_t ComputeCharacterSheetUpdateRequired(CNWSPlayer * pPlayer);
    void SetCreatureDisplayed(OBJECT_ID oidCreature);

#ifdef NWN_CLASS_EXTENSION_CNWSPlayerCharSheetGUI
    NWN_CLASS_EXTENSION_CNWSPlayerCharSheetGUI
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPlayerCharSheetGUI)
#endif
