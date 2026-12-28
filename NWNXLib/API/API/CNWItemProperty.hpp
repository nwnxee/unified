#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWItemProperty)
#endif

struct CNWItemProperty
{
    uint16_t m_nPropertyName;
    uint16_t m_nSubType;
    uint8_t m_nCostTable;
    uint16_t m_nCostTableValue;
    uint8_t m_nParam1;
    uint8_t m_nParam1Value;
    uint8_t m_nChanceOfAppearing;
    BOOL m_bUseable;
    uint8_t m_nUsesPerDay;
    uint8_t m_nDurationType;
    CExoString m_sCustomTag;
    uint64_t m_nID;

    static uint64_t m_nNextID;

    CNWItemProperty() : m_nPropertyName(0), m_nSubType(0), m_nCostTable(0), m_nCostTableValue(0), m_nParam1(0), m_nParam1Value(0), m_nChanceOfAppearing(0), m_bUseable(0), m_nUsesPerDay(0), m_nDurationType(0), m_nID(0) {}

#ifdef NWN_CLASS_EXTENSION_CNWItemProperty
    NWN_CLASS_EXTENSION_CNWItemProperty
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWItemProperty)
#endif
