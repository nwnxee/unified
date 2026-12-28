#pragma once
#include "nwn_api.hpp"

#include <cstddef>

#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "NWCompressedBuffer_CompressionProvider.hpp"
#include "RESTYPE.hpp"

struct CExoString;
struct DataBlock;
struct DataView;

namespace NWCompressedBuffer {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWCompressedBuffer_ZstdCompressionProvider)
#endif

struct ZstdCompressionProvider : CompressionProvider
{
    ZstdCompressionProvider();
    ~ZstdCompressionProvider();
    size_t MinCompressBufferSize(size_t inSize) override;
    bool ShouldCompress(const DataViewRef& inData, RESTYPE advisoryResType) override;
    DataBlockRef CompressBuffer(const DataViewRef& inData, RESTYPE advisoryResType) override;
    DataBlockRef DecompressBuffer(const DataViewRef& inData, size_t uncompressedSize) override;
    bool VerifyCompressedBuffer(const DataViewRef& inData, size_t& expectedSize, const CExoString & debugOrigin) override;

#ifdef NWN_CLASS_EXTENSION_NWCompressedBuffer_ZstdCompressionProvider
    NWN_CLASS_EXTENSION_NWCompressedBuffer_ZstdCompressionProvider
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWCompressedBuffer_ZstdCompressionProvider)
#endif

}
