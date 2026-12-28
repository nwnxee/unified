#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLinkedListInternal.hpp"
#include "CExoLinkedListPosition.hpp"

struct CExoLinkedListNode;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoLinkedList)
#endif

template<class T>
struct CExoLinkedList
{
    CExoLinkedListInternal * m_pcExoLinkedListInternal;

    CExoLinkedList();
    ~CExoLinkedList();
    CExoLinkedListPosition AddHead(T * Object);
    CExoLinkedListPosition AddTail(T * Object);
    CExoLinkedListPosition AddAfter(T * Object, CExoLinkedListPosition Position);
    CExoLinkedListPosition AddBefore(T * Object, CExoLinkedListPosition Position);
    uint32_t Count();
    T * GetAtPos(CExoLinkedListPosition Position);
    T * GetHead();
    CExoLinkedListPosition GetHeadPos();
    T * GetNext(CExoLinkedListPosition & Position);
    T * GetPrev(CExoLinkedListPosition & Position);
    T * GetTail();
    CExoLinkedListPosition GetTailPos();
    BOOL IsEmpty();
    T * RemoveHead();
    T * RemoveTail();
    T * Remove(CExoLinkedListPosition Position);

#ifdef NWN_CLASS_EXTENSION_CExoLinkedList
    NWN_CLASS_EXTENSION_CExoLinkedList
#endif
};

template<class T>
CExoLinkedList<T>::CExoLinkedList()
{
    m_pcExoLinkedListInternal = new CExoLinkedListInternal();
}

template<class T>
CExoLinkedList<T>::~CExoLinkedList()
{
    delete m_pcExoLinkedListInternal;
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::AddHead(T * Object)
{
    return m_pcExoLinkedListInternal->AddHead(Object);
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::AddTail(T * Object)
{
    return m_pcExoLinkedListInternal->AddTail(Object);
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::AddAfter(T * Object, CExoLinkedListPosition Position)
{
    return m_pcExoLinkedListInternal->AddAfter(Object, Position);
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::AddBefore(T * Object, CExoLinkedListPosition Position)
{
    return m_pcExoLinkedListInternal->AddBefore(Object, Position);
}

template<class T>
uint32_t CExoLinkedList<T>::Count()
{
    return m_pcExoLinkedListInternal->Count();
}

template<class T>
T * CExoLinkedList<T>::GetAtPos(CExoLinkedListPosition Position)
{
    return (T *) m_pcExoLinkedListInternal->GetAtPos(Position);
}

template<class T>
T * CExoLinkedList<T>::GetHead()
{
    return (T *) m_pcExoLinkedListInternal->GetHead();
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::GetHeadPos()
{
    return m_pcExoLinkedListInternal->GetHeadPos();
}

template<class T>
T * CExoLinkedList<T>::GetNext(CExoLinkedListPosition & Position)
{
    return (T *) m_pcExoLinkedListInternal->GetNext(Position);
}

template<class T>
T * CExoLinkedList<T>::GetPrev(CExoLinkedListPosition & Position)
{
    return (T *) m_pcExoLinkedListInternal->GetPrev(Position);
}

template<class T>
T * CExoLinkedList<T>::GetTail()
{
    return (T *) m_pcExoLinkedListInternal->GetTail();
}

template<class T>
CExoLinkedListPosition CExoLinkedList<T>::GetTailPos()
{
    return m_pcExoLinkedListInternal->GetTailPos();
}

template<class T>
BOOL CExoLinkedList<T>::IsEmpty()
{
    return m_pcExoLinkedListInternal->IsEmpty();
}

template<class T>
T * CExoLinkedList<T>::RemoveHead()
{
    return (T *) m_pcExoLinkedListInternal->RemoveHead();
}

template<class T>
T * CExoLinkedList<T>::RemoveTail()
{
    return (T *) m_pcExoLinkedListInternal->RemoveTail();
}

template<class T>
T * CExoLinkedList<T>::Remove(CExoLinkedListPosition Position)
{
    return (T *) m_pcExoLinkedListInternal->Remove(Position);
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoLinkedList)
#endif
