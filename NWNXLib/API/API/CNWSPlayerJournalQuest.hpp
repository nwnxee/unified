#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CNWSPlayerJournalQuestUpdates.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPlayerJournalQuest)
#endif

struct CNWSPlayerJournalQuest
{
    BOOL m_bOpen;
    CExoArrayList<CNWSPlayerJournalQuestUpdates> m_lstModifications;
    BOOL m_bFullUpdateNeeded;

    CNWSPlayerJournalQuest()
    {
        m_bFullUpdateNeeded = true;
        m_bOpen = false;
    }

#ifdef NWN_CLASS_EXTENSION_CNWSPlayerJournalQuest
    NWN_CLASS_EXTENSION_CNWSPlayerJournalQuest
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPlayerJournalQuest)
#endif
