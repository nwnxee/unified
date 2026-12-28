#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"

struct CNWItemProperty;
struct CNWSCreature;
struct CNWSItem;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CItemPropertyApplierRemover)
#endif

struct CItemPropertyApplierRemover
{
    CItemPropertyApplierRemover() {}
    virtual ~CItemPropertyApplierRemover() {}
    virtual void InitializeItemProperties() = 0;
    virtual int32_t OnItemPropertyApplied(CNWSItem * pItem, CNWItemProperty * pItemProperty, CNWSCreature * pTargetCreature, uint32_t nTargetInventorySlot, BOOL bLoadingGame) = 0;
    virtual int32_t OnItemPropertyRemoved(CNWSItem * pItem, CNWItemProperty * pItemProperty, CNWSCreature * pTargetCreature, uint32_t nTargetInventorySlot) = 0;

#ifdef NWN_CLASS_EXTENSION_CItemPropertyApplierRemover
    NWN_CLASS_EXTENSION_CItemPropertyApplierRemover
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CItemPropertyApplierRemover)
#endif
