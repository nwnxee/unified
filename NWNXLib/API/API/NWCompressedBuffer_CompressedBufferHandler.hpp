#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>

#include "CExoString.hpp"
#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "NWCompressedBuffer_CompressionAlgorithm.hpp"
#include "NWCompressedBuffer_NullCompressionProvider.hpp"
#include "NWCompressedBuffer_ZlibCompressionProvider.hpp"
#include "NWCompressedBuffer_ZstdCompressionProvider.hpp"
#include "RESTYPE.hpp"

struct DataBlock;
struct DataView;

namespace NWCompressedBuffer {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWCompressedBuffer_CompressedBufferHandler)
#endif

struct CompressedBufferHandler
{
    const CompressionAlgorithm m_compressionAlgorithm;
    CExoString m_lastError;
    uint32_t m_magicBytes;
    mutable ZstdCompressionProvider m_cp_zstd;
    mutable ZlibCompressionProvider m_cp_zlib;
    mutable NullCompressionProvider m_cp_null;

    CompressedBufferHandler(uint32_t magicBytes, const CompressionAlgorithm& cp = CompressionAlgorithm::ZSTD) : m_compressionAlgorithm(cp), m_magicBytes(magicBytes) {}
    DataBlockRef CompressToBuffer(const DataViewRef& inData, RESTYPE inResType, const CExoString & debugOrigin);
    DataBlockRef DecompressFromBuffer(const DataViewRef& inData, const CExoString & debugOrigin);
    bool VerifyCompressedBuffer(const DataViewRef& inData, size_t& expectedSize, const CExoString & debugOrigin);
    bool CompressFile(const CExoString& inFile, const CExoString& outFile, const CExoString& debugOrigin);
    bool DecompressFile(const CExoString& inFile, const CExoString& outFile, const CExoString& debugOrigin);
    DataBlockRef Slurp(const CExoString& path, const CExoString& debugOrigin) noexcept;
    bool Barf(const CExoString& path, const DataViewRef& data, const CExoString& debugOrigin) noexcept;

#ifdef NWN_CLASS_EXTENSION_NWCompressedBuffer_CompressedBufferHandler
    NWN_CLASS_EXTENSION_NWCompressedBuffer_CompressedBufferHandler
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWCompressedBuffer_CompressedBufferHandler)
#endif

}
