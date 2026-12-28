#pragma once
#include "nwn_api.hpp"

#include <memory>

#include "Task_CExoTaskResult.hpp"

namespace Task {

template <typename T>
using CExoTaskResultRef = std::shared_ptr<CExoTaskResult<T>>;

}
