#pragma once
#include "nwn_api.hpp"

namespace NWCompressedBuffer {

enum class CompressionAlgorithm
{
    NONE = 0,
    ZLIB = 1,
    ZSTD = 2
};

}
