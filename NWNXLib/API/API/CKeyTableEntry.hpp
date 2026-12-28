#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CResRef.hpp"
#include "RESID.hpp"
#include "RESTYPE.hpp"

struct CRes;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CKeyTableEntry)
#endif

struct CKeyTableEntry
{
    CResRef m_cResRef;
    CRes * m_pRes;
    RESID m_nID;
    uint16_t m_nRefCount;
    RESTYPE m_nType;

    CKeyTableEntry()
    {
        m_pRes = nullptr;
    }

#ifdef NWN_CLASS_EXTENSION_CKeyTableEntry
    NWN_CLASS_EXTENSION_CKeyTableEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CKeyTableEntry)
#endif
