#pragma once
#include "nwn_api.hpp"

#include <utility>

namespace Task {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Task_CExoTaskResult)
#endif

template <typename T>
struct CExoTaskResult
{
    bool m_HasResult;
    T m_Result;

    CExoTaskResult(T&& result);
    T Get();

#ifdef NWN_CLASS_EXTENSION_Task_CExoTaskResult
    NWN_CLASS_EXTENSION_Task_CExoTaskResult
#endif
};

template <typename T>
CExoTaskResult<T>::CExoTaskResult(T&& result) : m_HasResult(true), m_Result(std::forward<T>(result)) {}

template <typename T>
T CExoTaskResult<T>::Get()
{
    m_HasResult = false;
    return std::move(m_Result);
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Task_CExoTaskResult)
#endif

}
