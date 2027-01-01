#include "Targets/Memory.hpp"

#include <cstdio>
#include <cstring>
#include <malloc.h>

namespace Profiler {

using namespace NWNXLib;

struct MemorySample
{
    uint64_t rss = 0;      // bytes
    uint64_t peakRss = 0;  // bytes
    uint64_t heap = 0;     // bytes; 0 where mallinfo2 is missing
    uint64_t threads = 0;
};

static MemorySample ReadSample()
{
    MemorySample sample;

    if (FILE* file = std::fopen("/proc/self/status", "re"))
    {
        char line[256];
        unsigned long long value;
        while (std::fgets(line, sizeof(line), file))
        {
            if (std::sscanf(line, "VmRSS: %llu kB", &value) == 1)
                sample.rss = value * 1024;
            else if (std::sscanf(line, "VmHWM: %llu kB", &value) == 1)
                sample.peakRss = value * 1024;
            else if (std::sscanf(line, "Threads: %llu", &value) == 1)
                sample.threads = value;
        }
        std::fclose(file);
    }

#if defined(__GLIBC__) && (__GLIBC__ > 2 || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 33))
    const auto info = mallinfo2();
    sample.heap = info.uordblks + info.hblkhd;
#endif

    return sample;
}

Memory::Memory(Services::MetricsProxy* metrics, std::chrono::seconds interval)
    : m_metrics(metrics), m_interval(interval)
{
    // Its own thread, so sampling costs the main loop nothing between samples.
    m_thread = std::thread([this] { Run(); });
}

Memory::~Memory()
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_stop = true;
    }
    m_wake.notify_all();
    if (m_thread.joinable())
        m_thread.join();
}

void Memory::Run()
{
    std::unique_lock<std::mutex> lock(m_mutex);
    while (!m_wake.wait_for(lock, m_interval, [this] { return m_stop; }))
    {
        const auto sample = ReadSample();

        // Metrics are not thread-safe: push on the main thread, as the resamplers do.
        auto* metrics = m_metrics;
        Tasks::QueueOnMainThread([metrics, sample]
        {
            metrics->Push("Memory",
            {
                { "RSS", std::to_string(sample.rss) },
                { "PeakRSS", std::to_string(sample.peakRss) },
                { "HeapInUse", std::to_string(sample.heap) },
                { "Threads", std::to_string(sample.threads) },
            });
        });
    }
}

}
