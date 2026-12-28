#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"

struct CVirtualMachineDebuggerInstance;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CVirtualMachineDebuggingContext)
#endif

struct CVirtualMachineDebuggingContext
{
    BOOL m_bStepInto;
    BOOL m_bStepOver;
    BOOL m_bRunToLineNumber;
    int32_t m_nLineNumberToRunTo;
    CVirtualMachineDebuggerInstance * m_pDebuggerInstance;

    CVirtualMachineDebuggingContext()
    {
        m_bStepInto = false;
        m_bStepOver = false;
        m_bRunToLineNumber = false;
        m_nLineNumberToRunTo = -1;

        m_pDebuggerInstance = nullptr;
    }

#ifdef NWN_CLASS_EXTENSION_CVirtualMachineDebuggingContext
    NWN_CLASS_EXTENSION_CVirtualMachineDebuggingContext
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CVirtualMachineDebuggingContext)
#endif
