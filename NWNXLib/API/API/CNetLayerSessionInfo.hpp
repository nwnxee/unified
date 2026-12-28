#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "CNetConnectionId.hpp"
#include "NWSync_Advertisement.hpp"

struct CExtendedServerInfo;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetLayerSessionInfo)
#endif

struct CNetLayerSessionInfo
{
    CNetConnectionId m_nConnectionId;
    CExoString m_sSessionName;
    uint32_t m_nPort;
    uint32_t m_nPingPacketSent[4];
    uint32_t m_nPingPacketReceived[4];
    uint32_t m_nPingTotalTime;
    uint32_t m_nPingNumPackets;
    BOOL m_bPingActive;
    uint32_t m_nPingPacketTimeout;
    CExtendedServerInfo* m_pExtendedInfo;
    BOOL m_bHasChanged;
    BOOL m_bServerDetailsChanged;
    BOOL m_bRecievedBNXR;
    uint32_t m_nLastUpdate;
    CExoString m_sVisibleAddress;
    NWSync::Advertisement m_nwsyncData;
    CExoString m_sAdvancedVersionString;

    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
    void Clean();

#ifdef NWN_CLASS_EXTENSION_CNetLayerSessionInfo
    NWN_CLASS_EXTENSION_CNetLayerSessionInfo
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetLayerSessionInfo)
#endif
