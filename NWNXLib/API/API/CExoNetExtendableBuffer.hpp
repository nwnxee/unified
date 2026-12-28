#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CNetConnectionId.hpp"

struct CExoNetFrameBuffer;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoNetExtendableBuffer)
#endif

struct CExoNetExtendableBuffer
{
    uint16_t m_nFirstFrame;
    uint32_t m_nFrameBufferWithFreeSpace;
    uint32_t m_nMsgs;
    uint32_t m_nMaxMsgs;
    uint32_t m_nBuffers;
    uint32_t m_nMaxBuffers;
    CExoNetFrameBuffer* m_aFrameBuffers[256];

    static const uint32_t FRAME_BUFFERS;
    static const uint16_t INVALID_FRAME;

    CExoNetExtendableBuffer();
    ~CExoNetExtendableBuffer();
    uint16_t GetUnusedFrame();
    BOOL SetFrameData(uint16_t nFrameIndex, uint8_t* pData, uint32_t nFrameSize, CNetConnectionId nConnectionId);
    uint16_t GetFirstUsedFrame();
    BOOL GetFrameData(uint16_t nFrameIndex, uint8_t** pData, uint32_t* nFrameSize, CNetConnectionId* nConnectionId, uint16_t* nNextFrame);
    uint8_t* GetFramePointer(uint16_t nFrameIndex);
    uint32_t GetFrameSize(uint16_t nFrameIndex);
    CNetConnectionId GetFrameConnectionId(uint16_t nFrameIndex);
    uint32_t ChangeFrameReference(uint16_t nFrameIndex, int32_t nIncrement);
    void GetCurrentUsage(uint32_t* nMsgs, uint32_t* nBuffers);
    void GetMaximumUsage(uint32_t* nMaxMsgs, uint32_t* nMaxBuffers);

#ifdef NWN_CLASS_EXTENSION_CExoNetExtendableBuffer
    NWN_CLASS_EXTENSION_CExoNetExtendableBuffer
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoNetExtendableBuffer)
#endif
