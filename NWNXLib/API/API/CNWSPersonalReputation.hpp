#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPersonalReputation)
#endif

struct CNWSPersonalReputation
{
    uint32_t m_nDay;
    uint32_t m_nTime;
    BOOL m_bValueDecays;
    int32_t m_nDurationInSeconds;
    OBJECT_ID m_oidCreature;
    int32_t m_nAmount;

    CNWSPersonalReputation()
    {
        m_nDay = 0;
        m_nTime = 0;
        m_oidCreature = 0x7f000000;
        m_nAmount = 0;
        m_bValueDecays = true;
        m_nDurationInSeconds = 180;
    }
    CNWSPersonalReputation operator=(const CNWSPersonalReputation cOriginal)
    {
        m_nDay = cOriginal.m_nDay;
        m_nTime = cOriginal.m_nTime;
        m_oidCreature = cOriginal.m_oidCreature;
        m_nAmount = cOriginal.m_nAmount;
        m_bValueDecays = cOriginal.m_bValueDecays;
        m_nDurationInSeconds = cOriginal.m_nDurationInSeconds;

        return *this;
    }

#ifdef NWN_CLASS_EXTENSION_CNWSPersonalReputation
    NWN_CLASS_EXTENSION_CNWSPersonalReputation
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPersonalReputation)
#endif
