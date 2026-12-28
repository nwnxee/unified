#pragma once
#include "nwn_api.hpp"

#include <memory>

struct CVirtualMachineDebuggerInstance;

using VMDebuggerInstance = std::shared_ptr<CVirtualMachineDebuggerInstance>;
