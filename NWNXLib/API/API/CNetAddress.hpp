#pragma once
#include "nwn_api.hpp"

#include <arpa/inet.h>
#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetAddress)
#endif

struct CNetAddress
{
    struct in_addr m_addr;

    explicit CNetAddress() : m_addr({ 0 }) {}
    explicit CNetAddress(struct in_addr addr) : m_addr(addr) {}
    uint32_t ToNetworkByteOrder() const
    {
        return m_addr.s_addr;
    }

#ifdef NWN_CLASS_EXTENSION_CNetAddress
    NWN_CLASS_EXTENSION_CNetAddress
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetAddress)
#endif
