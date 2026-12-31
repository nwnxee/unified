#pragma once

#include "nwnx.hpp"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

namespace Profiler {

class Memory
{
public:
    Memory(NWNXLib::Services::MetricsProxy* metrics, std::chrono::seconds interval);
    ~Memory();

private:
    void Run();

    NWNXLib::Services::MetricsProxy* m_metrics;
    std::chrono::seconds m_interval;
    std::mutex m_mutex;
    std::condition_variable m_wake;
    bool m_stop = false;
    std::thread m_thread;
};

}
