#pragma once
#include "nwn_api.hpp"

#include <functional>

#include "CExoString.hpp"
#include "Task_CExoBaseTask.hpp"
#include "Task_CExoTaskResultRef.hpp"

namespace Task {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Task_CExoTask)
#endif

template <typename Ret>
struct CExoTask : CExoBaseTask
{
    const std::function<Ret(void)> m_Func;
    CExoTaskResultRef<Ret> m_Result;

    CExoTask(std::function<Ret(void)> func, const CExoString& name);
    CExoTaskResultRef<Ret> GetResult();
    void Run() override;
    CExoTaskResultRef<Ret> CollectResult();

#ifdef NWN_CLASS_EXTENSION_Task_CExoTask
    NWN_CLASS_EXTENSION_Task_CExoTask
#endif
};

template <typename Ret>
CExoTask<Ret>::CExoTask(std::function<Ret(void)> func, const CExoString& name) : CExoBaseTask(name), m_Func(func) {}

template <typename Ret>
CExoTaskResultRef<Ret> CExoTask<Ret>::GetResult()
{
    return m_Result;
}

template <typename Ret>
void CExoTask<Ret>::Run()
{
    m_Result = CollectResult();
}

template <typename Ret>
CExoTaskResultRef<Ret> CExoTask<Ret>::CollectResult()
{
    return std::make_shared<CExoTaskResult<Ret>>(m_Func());
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Task_CExoTask)
#endif

}
