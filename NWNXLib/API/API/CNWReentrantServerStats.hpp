#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "CUUID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWReentrantServerStats)
#endif

struct CNWReentrantServerStats
{
    BOOL m_bStallServer;
    uint32_t m_nStallEvent;
    uint32_t m_nCompletedWork;
    uint32_t m_nTotalWork;
    BOOL m_bFirstRenderOfStall;
    BOOL m_bLastRenderOfStall;
    CUUID m_cUUID;
    CExoString m_sStallEvent;
    CExoString m_sStallEvent2;
    CExoString m_sStallEvent3;
    uint32_t m_nStallEventDWORD;
    uint32_t m_nStallEventDWORD2;
    uint32_t m_nStallEventError;

    CNWReentrantServerStats()
    {
        m_bStallServer = false;
        m_nStallEvent = 0;
        m_nTotalWork = 0;
        m_nCompletedWork = 0;
        m_bFirstRenderOfStall = false;
        m_bLastRenderOfStall = false;
    }

#ifdef NWN_CLASS_EXTENSION_CNWReentrantServerStats
    NWN_CLASS_EXTENSION_CNWReentrantServerStats
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWReentrantServerStats)
#endif
