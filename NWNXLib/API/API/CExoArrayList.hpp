#pragma once
#include "nwn_api.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <type_traits>

#include "BOOL.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoArrayList)
#endif

template <class T>
struct CExoArrayList
{
    T * element;
    int32_t num;
    int32_t array_size;

    CExoArrayList(int32_t s = 0);
    CExoArrayList(const CExoArrayList<T> & list);
    ~CExoArrayList();
    CExoArrayList(std::initializer_list<T> init)
    {
        num = 0;
        array_size = 0;
        element = nullptr;
        for (auto& e : init) Add(e);
    }
    CExoArrayList<T> & operator=(const CExoArrayList<T> & list);
    T & operator[](int32_t i) const;
    void Allocate(int32_t s);
    int32_t GetSize() const
    {
        return num;
    }
    void SetSize(int32_t s);
    void Pack();
    void Add(T t);
    BOOL AddUnique(T t);
    BOOL Contains(T t) const;
    BOOL DerefContains(T t) const;
    void Insert(T t, int32_t k);
    int32_t IndexOf(T t) const;
    void Remove(T t);
    void DelIndex(int32_t i);
    void SwapWithLastAndDelete(int32_t i);
    T* begin()
    {
        return &element[0];
    }
    T* end()
    {
        return &element[num];
    }
    const T* begin() const
    {
        return &element[0];
    }
    const T* end() const
    {
        return &element[num];
    }
    bool operator==(const CExoArrayList<T>& rhs) const
    {
        if (num != rhs.num) return false;
        for (int32_t idx = 0; idx < num; idx++)
            if (element[idx] != rhs.element[idx]) return false;
        return true;
    }
    bool operator!=(const CExoArrayList<T>& rhs) const
    {
        return !(*this == rhs);
    }
    template <typename Cmp>
    void Sort(Cmp cmp)
    {
        std::sort(begin(), end(), cmp);
    }
    void Sort()
    {
        std::sort(begin(), end());
    }

#ifdef NWN_CLASS_EXTENSION_CExoArrayList
    NWN_CLASS_EXTENSION_CExoArrayList
#endif
};

template <class T>
CExoArrayList<T>::CExoArrayList(int32_t s)
{
    num=0;
    array_size = 0;
    element = nullptr;
    if(s)
    {
        Allocate(s);
    }
}

template <class T>
CExoArrayList<T>::CExoArrayList(const CExoArrayList<T> & list)
{
    num=0;
    array_size = 0;
    element = nullptr;
    if (list.num)
    {
        if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
        {
            SetSize(list.num);
            memcpy(element, list.element, num * sizeof(T));
        }
        else
        {
            Allocate(list.num);
            for (int32_t i = 0; i<list.num; i++)
            {
                Add(list[i]);
            }
        }
    }
}

template <class T>
CExoArrayList<T>::~CExoArrayList()
{
    SetSize(0);
}

template <class T>
CExoArrayList<T> & CExoArrayList<T>::operator=(const CExoArrayList<T> & list)
{
    if (this == &list) return *this;

    if (list.num)
    {
        if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
        {
            SetSize(list.num);
            memcpy(element, list.element, num * sizeof(T));
        }
        else
        {
            num = 0;
            Allocate(list.num);
            for (int32_t i = 0; i <list.num; i++)
            {
                Add(list[i]);
            }
        }
    }
    else
    {
        SetSize(0);
    }
    return *this;
}

template <class T>
T & CExoArrayList<T>::operator[](int32_t i) const
{
    assert(i>=0 && i<num);
    return element[i];
}

template <class T>
void CExoArrayList<T>::Allocate(int32_t s)
{
    assert(s>0);

    if (s <= array_size)
        return;

    array_size = s;
    num = (std::min)(num,array_size);

    if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
    {
        element = (T*)realloc((void*)element, sizeof(T) * array_size);
        assert(element != nullptr);
    }
    else
    {
        T *old = element;
        element = new T[array_size];
        assert(element != nullptr);
        if (old)
        {
            for (int32_t i = 0; i < num; i++)
            {
                element[i] = old[i];
            }
            delete []old;
        }
    }
}

template <class T>
void CExoArrayList<T>::SetSize(int32_t s)
{
    if(s==0)
    {
        if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
        {
            free(element);
        }
        else
        {
            delete []element;
        }
        element = nullptr;
        array_size = s;
    }
    else
    {
        Allocate(s);
    }
    num=s;
}

template <class T>
void CExoArrayList<T>::Pack()
{
    array_size = 0;
    Allocate(num);
}

template <class T>
void CExoArrayList<T>::Add(T t)
{
    assert(num<=array_size);
    if(num==array_size)
    {
        Allocate((array_size)?array_size *2:16);
    }
    element[num++] = t;
}

template <class T>
BOOL CExoArrayList<T>::AddUnique(T t)
{
    if(!Contains(t))
    {
        Add(t);
        return true;
    }
    return false;
}

template <class T>
BOOL CExoArrayList<T>::Contains(T t) const
{
    if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value) && num > 16)
    {
        if (element[num-1] == t)
            return true;

        T old = element[num-1];
        element[num-1] = t;
        int32_t i = 0;
        while (element[i] != t)
            i++;

        element[num-1] = old;
        return i < (num-1);
    }

    for(int32_t i=0; i<num; i++)
    {
        if(element[i] == t)
            return true;
    }
    return false;
}

template <class T>
BOOL CExoArrayList<T>::DerefContains(T t) const
{
    int32_t i;
    for ( i=0 ; i<num ; i++ )
    {
        if ( *(element[i]) == *t )
        {
            return true;
        }
    }
    return false;
}

template <class T>
void CExoArrayList<T>::Insert(T t, int32_t k)
{
    assert(k>=0 && k<num+1);
    Add(t);
    if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
    {
        memmove(&element[k+1], &element[k], (num-k-1) * sizeof(T));
    }
    else
    {
        int32_t i = num - 1;
        while(i>k)
        {
            element[i]=element[i-1];
            i--;
        }
        assert(i==k);
    }
    element[k]=t;
}

template <class T>
int32_t CExoArrayList<T>::IndexOf(T t) const
{
    if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value) && num > 16)
    {
        if (element[num - 1] == t)
            return num - 1;

        T old = element[num - 1];
        element[num - 1] = t;
        int32_t i = 0;
        while (element[i] != t)
            i++;

        element[num - 1] = old;
        return (i < (num - 1) ? i : -1);
    }

    for (int32_t i = 0; i < num; i++)
    {
        if (element[i] == t)
            return i;
    }
    return -1;
}

template <class T>
void CExoArrayList<T>::Remove(T t)
{
    int32_t i;

    i = IndexOf(t);

    if (i < 0) return;

    DelIndex(i);
}

template <class T>
void CExoArrayList<T>::DelIndex(int32_t i)
{
    assert(i>=0 && i<num);

    if (i >= num || i < 0)
        return;

    num--;

    if ((std::is_integral<T>::value || std::is_pointer<T>::value || std::is_pod<T>::value))
    {
        memmove(&element[i], &element[i+1], (num-i) * sizeof(T));
    }
    else
    {
        while(i<num)
        {
            element[i] = element[i+1];
            i++;
        }
    }
}

template <class T>
void CExoArrayList<T>::SwapWithLastAndDelete(int32_t i)
{
    assert(i>=0 && i<num);

    if (i >= num || i < 0)
        return;

    element[i] = element[num-1];
    num--;
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoArrayList)
#endif
