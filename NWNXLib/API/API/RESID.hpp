#pragma once
#include "nwn_api.hpp"

#include <cassert>
#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(RESID)
#endif

struct RESID
{
    uint32_t m_resFileSource;
    uint32_t m_resFileId;
    uint32_t m_resTableId;
    uint32_t m_resItemId;

    RESID() : m_resFileSource(0), m_resFileId(0), m_resTableId(0), m_resItemId(0) {}
    RESID(uint32_t fileSource, uint32_t fileId, uint32_t tableId, uint32_t itemId) : m_resFileSource(fileSource), m_resFileId(fileId), m_resTableId(tableId), m_resItemId(itemId)
    {
        assert(fileSource > 0 && fileSource <= 5);
    }

#ifdef NWN_CLASS_EXTENSION_RESID
    NWN_CLASS_EXTENSION_RESID
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(RESID)
#endif
