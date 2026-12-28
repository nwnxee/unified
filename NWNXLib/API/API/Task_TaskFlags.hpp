#pragma once
#include "nwn_api.hpp"

#include <cstdint>

namespace Task {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Task_TaskFlags)
#endif

struct TaskFlags
{
    enum Enum : std::uint64_t
    {
        MainThread = 1 << 0,
        GeneralWork = 1 << 1,
        All = GeneralWork
    };

#ifdef NWN_CLASS_EXTENSION_Task_TaskFlags
    NWN_CLASS_EXTENSION_Task_TaskFlags
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Task_TaskFlags)
#endif

}
