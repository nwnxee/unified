#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLinkedListNode.hpp"
#include "CExoLinkedListPosition.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoLinkedListInternal)
#endif

struct CExoLinkedListInternal
{
    CExoLinkedListPosition pHead;
    CExoLinkedListPosition pTail;
    uint32_t m_nCount;

    CExoLinkedListInternal()
    {
        pHead = pTail = nullptr; m_nCount=0;
    }
    ~CExoLinkedListInternal();
    CExoLinkedListPosition AddHead(void * Object);
    CExoLinkedListPosition AddTail(void * Object);
    CExoLinkedListPosition AddAfter(void * Object, CExoLinkedListPosition Position);
    CExoLinkedListPosition AddBefore(void * Object, CExoLinkedListPosition Position);
    uint32_t Count()
    {
        return m_nCount;
    }
    void * GetAtPos(CExoLinkedListPosition Position);
    void * GetHead()
    {
        if (pHead == nullptr) return nullptr; else return pHead->pObject;
    }
    CExoLinkedListPosition GetHeadPos()
    {
        return pHead;
    }
    void * GetNext(CExoLinkedListPosition & Position);
    void * GetPrev(CExoLinkedListPosition & Position);
    void * GetTail()
    {
        if (pTail == nullptr) return nullptr; else return pTail->pObject;
    }
    CExoLinkedListPosition GetTailPos()
    {
        return pTail;
    }
    BOOL IsEmpty()
    {
        return (pHead == nullptr);
    }
    void * RemoveHead();
    void * RemoveTail();
    void * Remove(CExoLinkedListPosition Position);

#ifdef NWN_CLASS_EXTENSION_CExoLinkedListInternal
    NWN_CLASS_EXTENSION_CExoLinkedListInternal
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoLinkedListInternal)
#endif
