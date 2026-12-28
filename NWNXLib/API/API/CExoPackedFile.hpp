#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "RESID.hpp"

struct CExoFile;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoPackedFile)
#endif

struct CExoPackedFile
{
    CExoString m_sFileName;
    uint16_t m_wDrives;
    uint32_t m_nFileSize;
    CExoFile * m_pExoFile;
    int32_t m_nRefCount;
    BOOL m_bLoaded;
    BOOL m_bHeaderLoaded;

    CExoPackedFile();
    virtual ~CExoPackedFile();
    virtual void AddRefCount() = 0;
    virtual BOOL CloseFile() = 0;
    virtual void DeleteRefCount() = 0;
    virtual CExoFile * GetFile();
    virtual uint32_t GetResourceSize(RESID nID) = 0;
    virtual BOOL Initialize() = 0;
    virtual BOOL OpenFile() = 0;
    virtual uint32_t ReadResource(RESID nID, void * pData, uint32_t nSize, uint32_t nDataOffset) = 0;
    virtual BOOL LoadHeader(const char* expectOid, uint8_t nType = 0) = 0;
    virtual BOOL UnloadHeader() = 0;
    uint32_t ReadNWCompressedBuffer(void* outBuffer, uint32_t outBufSize, uint32_t readLength);

#ifdef NWN_CLASS_EXTENSION_CExoPackedFile
    NWN_CLASS_EXTENSION_CExoPackedFile
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoPackedFile)
#endif
