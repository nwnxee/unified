#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(DataStream)
#endif

struct DataStream
{
    explicit DataStream() {}
    virtual ~DataStream() {}
    virtual bool HasErrored() = 0;
    virtual std::string GetErrorMessage() = 0;
    virtual bool HasKnownLength() = 0;
    virtual size_t GetLength() = 0;
    virtual bool Seek(int64_t offset, int whence) = 0;
    virtual size_t Tell() = 0;
    virtual bool IsEOS() = 0;
    static void SeekOffsetClamped(size_t& current, size_t length, int64_t offset, int whence);

#ifdef NWN_CLASS_EXTENSION_DataStream
    NWN_CLASS_EXTENSION_DataStream
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(DataStream)
#endif
