#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoArrayList.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(List)
#endif

template <class T>
struct List : CExoArrayList<T>
{
    List(int32_t s = 0) : CExoArrayList<T>(s) {}
    List(const List<T>& list) : CExoArrayList<T>(list) {}
    ~List()
    {
        CExoArrayList<T>::SetSize(0);
    }
    void allocate(int32_t s)
    {
        CExoArrayList<T>::Allocate(s);
    }

#ifdef NWN_CLASS_EXTENSION_List
    NWN_CLASS_EXTENSION_List
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(List)
#endif
