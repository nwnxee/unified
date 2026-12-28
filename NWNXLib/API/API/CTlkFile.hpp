#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <unordered_map>

#include "BOOL.hpp"
#include "CExoFile.hpp"
#include "CExoString.hpp"
#include "STRREF.hpp"
#include "STR_RES.hpp"
#include "TLK_FILE_HEADER.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CTlkFile)
#endif

struct CTlkFile : CExoFile
{
    TLK_FILE_HEADER m_header;
    std::unordered_map<STRREF, STR_RES> m_cache;

    static const uint32_t TLK_FILE_TYPE;
    static const char* TLK_FILE_VERSION;

    CTlkFile(CExoString sFileName);
    CTlkFile(const void* pMemoryBuffer, int32_t nSize);
    virtual ~CTlkFile() {}
    BOOL ReadHeader();

#ifdef NWN_CLASS_EXTENSION_CTlkFile
    NWN_CLASS_EXTENSION_CTlkFile
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CTlkFile)
#endif
