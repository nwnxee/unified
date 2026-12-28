#pragma once
#include "nwn_api.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DistinctSimpleType)
#endif

template<typename T>
struct DistinctSimpleType
{
    T m_id;

    DistinctSimpleType(const DistinctSimpleType& other) = default;
    DistinctSimpleType(DistinctSimpleType&& other) = default;
    DistinctSimpleType& operator=(const DistinctSimpleType& other) = default;
    DistinctSimpleType& operator=(DistinctSimpleType&& other) = default;
    bool operator==(const DistinctSimpleType& rhs) const
    {
        return m_id == rhs.m_id;
    }
    bool operator!=(const DistinctSimpleType& rhs) const
    {
        return !(*this == rhs);
    }
    T operator*() const
    {
        return m_id;
    }
    explicit DistinctSimpleType(T initial) : m_id(initial) {}

#ifdef NWN_CLASS_EXTENSION_DistinctSimpleType
    NWN_CLASS_EXTENSION_DistinctSimpleType
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DistinctSimpleType)
#endif
