#pragma once
#include "nwn_api.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

#include "DataStream.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataWriteStream)
#endif

struct DataWriteStream : virtual DataStream
{
    virtual ~DataWriteStream() {}
    virtual int64_t Write(const void* data, size_t size) noexcept = 0;
    virtual void Flush() noexcept = 0;

#ifdef NWN_CLASS_EXTENSION_DataWriteStream
    NWN_CLASS_EXTENSION_DataWriteStream
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataWriteStream)
#endif
