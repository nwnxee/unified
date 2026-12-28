#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "DataBlockRef.hpp"
#include "DataView.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataBlock)
#endif

struct DataBlock : DataView
{
    static DataBlockRef Steal(void* data, size_t size)
    {
        auto ret = std::make_shared<DataBlock>(0);
        ret->m_shared->m_data = data;
        ret->m_shared->m_used = size;
        ret->m_shared->m_allocated = size;
        ret->m_shared->m_owned = true;
        return ret;
    }
    static DataBlockRef FromBase64(const std::string& base64);
    explicit DataBlock(size_t preallocate = 0) : DataView(nullptr, 0)
    {
        m_shared->m_owned = true;
        if (preallocate > 0)
            AllocateAtLeast(preallocate);
    }
    explicit DataBlock(const void * data, size_t length) : DataView(nullptr, 0)
    {
        Append(data, length);
        m_shared->m_owned = true;
    }
    explicit DataBlock(const std::vector<uint8_t>& data) : DataView(nullptr, 0)
    {
        Append(data.data(), data.size());
        m_shared->m_owned = true;
    }
    explicit DataBlock(const std::string& data) : DataView(nullptr, 0)
    {
        Append(data.data(), data.size());
        m_shared->m_owned = true;
    }
    void* Data()
    {
        return m_shared->m_data;
    }
    void AllocateAtLeast(size_t length);
    void MarkUsed(size_t length);
    void Prepend(const void* payload, size_t length, size_t chunkSize = 0);
    void Append(const void* payload, size_t length, size_t chunkSize = 0);
    void Compact();

#ifdef NWN_CLASS_EXTENSION_DataBlock
    NWN_CLASS_EXTENSION_DataBlock
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataBlock)
#endif
