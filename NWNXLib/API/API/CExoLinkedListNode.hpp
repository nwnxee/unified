#pragma once
#include "nwn_api.hpp"

#include "CExoLinkedListPosition.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoLinkedListNode)
#endif

struct CExoLinkedListNode
{
    CExoLinkedListPosition pPrev;
    CExoLinkedListPosition pNext;
    void * pObject;

    CExoLinkedListNode()
    {
        pObject = nullptr; pPrev = pNext = nullptr;
    }

#ifdef NWN_CLASS_EXTENSION_CExoLinkedListNode
    NWN_CLASS_EXTENSION_CExoLinkedListNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoLinkedListNode)
#endif
