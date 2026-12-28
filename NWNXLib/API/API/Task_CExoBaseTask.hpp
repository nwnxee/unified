#pragma once
#include "nwn_api.hpp"

#include <atomic>
#include <cstdint>

#include "CExoString.hpp"

namespace Task {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Task_CExoBaseTask)
#endif

struct CExoBaseTask
{
    const CExoString m_Name;
    std::atomic<bool> m_Queued;
    std::atomic<bool> m_Started;
    std::atomic<bool> m_Finished;
    std::uint32_t m_QueuedThreadId;
    std::uint32_t m_StartedThreadId;
    std::uint32_t m_FinishedThreadId;

    virtual ~CExoBaseTask();
    virtual void Run() = 0;
    CExoBaseTask(const CExoString& name);
    const CExoString& GetName() const;
    bool IsQueued() const;
    bool IsStarted() const;
    bool IsFinished() const;
    bool AttemptQueue();
    bool AttemptStart();
    bool AttemptFinish();
    bool Finished() const;
    void WaitFor() const;

#ifdef NWN_CLASS_EXTENSION_Task_CExoBaseTask
    NWN_CLASS_EXTENSION_Task_CExoBaseTask
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Task_CExoBaseTask)
#endif

}
