#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetPort)
#endif

struct CNetPort
{
    uint16_t m_port;

    explicit CNetPort() : m_port(0) {}
    uint16_t ToNetworkByteOrder() const
    {
        return m_port;
    }

#ifdef NWN_CLASS_EXTENSION_CNetPort
    NWN_CLASS_EXTENSION_CNetPort
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetPort)
#endif
