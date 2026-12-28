#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

#include "DataReadStream.hpp"
#include "DataStream.hpp"
#include "DataView.hpp"
#include "DataViewRef.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataViewStream)
#endif

struct DataViewStream : DataReadStream
{
    DataViewRef m_view;
    size_t m_offset = 0;

    explicit DataViewStream(void* data, size_t size) : m_view(std::make_shared<DataView>(data, size)) {}
    explicit DataViewStream(DataViewRef ptr) : m_view(ptr) {}
    bool HasErrored() override;
    std::string GetErrorMessage() override;
    DataViewRef Read(size_t count, bool block) noexcept override;
    bool IsEOS() override;
    bool HasKnownLength() override;
    size_t GetLength() override;
    bool Seek(int64_t offset, int whence) override;
    size_t Tell() override;
    size_t GetAvailableBytesNonBlocking() override;

#ifdef NWN_CLASS_EXTENSION_DataViewStream
    NWN_CLASS_EXTENSION_DataViewStream
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataViewStream)
#endif
