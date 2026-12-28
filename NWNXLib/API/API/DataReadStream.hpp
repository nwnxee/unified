#pragma once
#include "nwn_api.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "DataStream.hpp"
#include "DataViewRef.hpp"

struct DataView;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataReadStream)
#endif

struct DataReadStream : virtual DataStream
{
    struct DataStreamError : std::runtime_error
    {
        DataStreamError(const std::string& msg) : std::runtime_error(msg) {}
    };

    struct ReadOverflowError : DataStreamError
    {
        ReadOverflowError() : DataStreamError("ReadOverflowError") {}
    };

    size_t m_readahead;

    explicit DataReadStream() : DataStream(), m_readahead(0) {}
    virtual ~DataReadStream() {}
    virtual size_t GetAvailableBytesNonBlocking() = 0;
    virtual DataViewRef Read(size_t count, bool block) noexcept = 0;
    virtual DataViewRef ReadAll(bool block) noexcept;

#ifdef NWN_CLASS_EXTENSION_DataReadStream
    NWN_CLASS_EXTENSION_DataReadStream
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataReadStream)
#endif
