#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CRes.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResNSS)
#endif

struct CResNSS : CRes
{
    BOOL m_bLoaded;
    uint32_t m_nNSSNormalSize;
    uint8_t * m_pNSSData;

    CResNSS();
    virtual ~CResNSS();
    uint8_t * GetNSSDataPtr();
    uint32_t GetNSSSize();
    BOOL IsLoaded();
    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

#ifdef NWN_CLASS_EXTENSION_CResNSS
    NWN_CLASS_EXTENSION_CResNSS
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResNSS)
#endif
