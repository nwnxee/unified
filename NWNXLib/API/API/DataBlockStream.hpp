#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>

#include "DataBlock.hpp"
#include "DataBlockRef.hpp"
#include "DataStream.hpp"
#include "DataViewRef.hpp"
#include "DataViewStream.hpp"
#include "DataWriteStream.hpp"

struct DataView;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataBlockStream)
#endif

struct DataBlockStream : DataViewStream, DataWriteStream
{
    DataBlockRef m_block;

    explicit DataBlockStream(DataBlockRef ptr = std::make_shared<DataBlock>()) : DataViewStream(ptr), m_block(ptr) {}
    int64_t Write(const void* data, size_t size) noexcept override;
    void Flush() noexcept override;

#ifdef NWN_CLASS_EXTENSION_DataBlockStream
    NWN_CLASS_EXTENSION_DataBlockStream
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataBlockStream)
#endif
