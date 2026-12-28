#pragma once
#include "nwn_api.hpp"

#include <memory>

#include "Task_CExoTask.hpp"

namespace Task {

template <typename Ret>
using CExoTaskRef = std::shared_ptr<CExoTask<Ret>>;

}
