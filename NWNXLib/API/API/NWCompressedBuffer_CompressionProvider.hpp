#pragma once
#include "nwn_api.hpp"

#include <cstddef>

#include "CExoString.hpp"
#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "RESTYPE.hpp"

struct DataBlock;
struct DataView;

namespace NWCompressedBuffer {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWCompressedBuffer_CompressionProvider)
#endif

struct CompressionProvider
{
    CExoString m_lastError;

    virtual size_t MinCompressBufferSize(size_t inSize) = 0;
    virtual bool ShouldCompress(const DataViewRef& inData, RESTYPE advisoryResType) = 0;
    virtual DataBlockRef CompressBuffer(const DataViewRef& inData, RESTYPE advisoryResType) = 0;
    virtual DataBlockRef DecompressBuffer(const DataViewRef& inData, size_t uncompressedSize) = 0;
    virtual bool VerifyCompressedBuffer(const DataViewRef& inData, size_t& expectedSize, const CExoString & debugOrigin) = 0;

#ifdef NWN_CLASS_EXTENSION_NWCompressedBuffer_CompressionProvider
    NWN_CLASS_EXTENSION_NWCompressedBuffer_CompressionProvider
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWCompressedBuffer_CompressionProvider)
#endif

}
