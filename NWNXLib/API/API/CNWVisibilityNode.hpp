#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWVisibilityNode)
#endif

struct CNWVisibilityNode
{
    OBJECT_ID m_oidCreature;
    uint8_t m_bSeen : 1;
    uint8_t m_bHeard : 1;
    uint8_t m_nSanctuary : 2;
    uint8_t m_bInvisible : 1;

    CNWVisibilityNode()
    {
        m_oidCreature = 0x7f000000;
        m_bSeen = 0;
        m_bHeard = 0;
        m_bInvisible = 0;
        m_nSanctuary = 0;
    }
    ~CNWVisibilityNode() {}

#ifdef NWN_CLASS_EXTENSION_CNWVisibilityNode
    NWN_CLASS_EXTENSION_CNWVisibilityNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWVisibilityNode)
#endif
