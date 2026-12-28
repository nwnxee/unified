#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLocString.hpp"
#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(SJournalEntry)
#endif

struct SJournalEntry
{
    CExoLocString szName;
    CExoLocString szText;
    uint32_t nCalendarDay;
    uint32_t nTimeOfDay;
    CExoString szPlot_Id;
    uint32_t nState;
    uint32_t nPriority;
    uint16_t nPictureIndex;
    BOOL bQuestCompleted;
    BOOL bQuestDisplayed;
    BOOL bUpdated;

    SJournalEntry() : nCalendarDay(0xffffffff), nTimeOfDay(0xffffffff), nState(0xffffffff), nPriority(0xffffffff), nPictureIndex(0xffff), bQuestCompleted(false), bQuestDisplayed(false), bUpdated(false) {}
    SJournalEntry * operator=(const SJournalEntry & sIn)
    {
        szName = sIn.szName;
        szText = sIn.szText;
        nCalendarDay = sIn.nCalendarDay;
        nTimeOfDay = sIn.nTimeOfDay;
        szPlot_Id = sIn.szPlot_Id;
        nState = sIn.nState;
        nPriority = sIn.nPriority;
        nPictureIndex = sIn.nPictureIndex;
        bQuestCompleted = sIn.bQuestCompleted;
        bQuestDisplayed = sIn.bQuestDisplayed;
        bUpdated = sIn.bUpdated;

        return this;
    }

#ifdef NWN_CLASS_EXTENSION_SJournalEntry
    NWN_CLASS_EXTENSION_SJournalEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(SJournalEntry)
#endif
