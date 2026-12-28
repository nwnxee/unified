#pragma once
#include "nwn_api.hpp"

#include <arpa/inet.h>
#include <cstdint>

#include "CNetAddress.hpp"
#include "CNetPort.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetPeer)
#endif

struct CNetPeer
{
    struct sockaddr_in m_address;

    explicit CNetPeer() : m_address({ 0 }) {}
    explicit CNetPeer(const CNetAddress& addr, const CNetPort& port)
    {
        m_address.sin_family = AF_INET;
        m_address.sin_addr.s_addr = addr.ToNetworkByteOrder();
        m_address.sin_port = port.ToNetworkByteOrder();
    }

#ifdef NWN_CLASS_EXTENSION_CNetPeer
    NWN_CLASS_EXTENSION_CNetPeer
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetPeer)
#endif
