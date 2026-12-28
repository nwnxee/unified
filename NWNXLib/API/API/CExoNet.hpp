#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CExoString.hpp"
#include "CNetConnectionId.hpp"
#include "CNetInstance.hpp"
#include "CNetPeer.hpp"
#include "RelayModeChange.hpp"

struct CExoNetInternal;
struct CNetAddress;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoNet)
#endif

struct CExoNet
{
    const CNetInstance m_nInstance;
    CExoNetInternal* m_pcExoNetInternal;

    static const uint32_t CONNECTIONS_MAXIMUM;
    static const uint32_t MAX_MESSAGE_LENGTH;
    static const uint32_t MIN_DESIRED_MESSAGE_LENGTH;
    static const uint32_t FRAME_HEADER_LENGTH;
    static const uint32_t FRAME_CRC_INCREMENT;
    static const uint32_t MESSAGETYPE_DATA;
    static const uint32_t MESSAGETYPE_ACK;
    static const uint32_t MESSAGETYPE_NAK;
    static const uint32_t MAX_NETADDRESS_CLEARTIME;
    static const uint32_t PORT_INVALIDPORT;
    static const uint32_t ADDRESS_TRANSLATION_PENDING;

    CExoNet(CNetInstance);
    ~CExoNet();
    BOOL InitializeUDP(uint32_t nPort);
    BOOL GetUDPInitialized();
    uint32_t GetUDPPort();
    BOOL ShutDownUDP();
    BOOL SendDirectMessage(CNetConnectionId nConnectionId, uint8_t* pData, uint32_t nMsgLength, uint32_t nPort);
    void StoreMessage(uint8_t* pData, uint32_t nMsgLength, CNetConnectionId nConnectionId);
    BOOL StartIncomingMessageProcessing();
    BOOL EndIncomingMessageProcessing();
    BOOL FetchIncomingMessage(CNetConnectionId* nConnectionId, uint8_t** pData, uint32_t* nMsgLength);
    BOOL RemoveIncomingMessage();
    CNetPeer GetNetworkAddressData(CNetConnectionId nConnectionId);
    CExoString GetNetworkAddressString(CNetConnectionId nConnectionId, BOOL bIncludePort = false);
    BOOL GetNetworkAddressRelayed(CNetConnectionId nConnectionId);
    CNetConnectionId SetNetworkAddressData(const CNetPeer& peer, RelayModeChange relayMode, const char * relayToken);
    BOOL CompareToLocalAddress(const CNetAddress& cAddr);
    void ClearNetworkAddressProtect();
    BOOL SetNetworkAddressProtect(CNetConnectionId nConnectionId, BOOL bValue);
    BOOL ClearUnusedNetworkAddresses(uint32_t nSeconds);
    void StartAddressTranslation(const CExoString& sInternetAddress);
    BOOL GetAddressTranslationResult(const CExoString& sInternetAddress, CExoArrayList<uint32_t>& nIPv4);
    void EndAddressTranslation(const CExoString& sInternetAddress);
    void SetCurrentMasterServerInternetAddress(const CNetPeer& peer);
    BOOL OpenTCPConnection(int32_t nSocketToUse, CExoString sHostName, int32_t nPort);
    int32_t GetTCPMessage(int32_t* nSocketMsg, char** pMessage, int32_t* nSize);
    BOOL SendTCPMessage(int32_t nSocketToUse, char* pMessage, int32_t nSize);
    BOOL CloseTCPConnection(int32_t nSocketToClose);
    BOOL SendMessageToPeer(const uint8_t* pData, uint32_t nMsgLength, const CNetPeer& cPeer);
    void SetRelayToUse(const CNetPeer&);
    CNetPeer GetRelayToUse();
    void SetRelaysEnabled(BOOL state);
    CExoString GetRouterPortMapDescription();
    void RegenerateCryptoKeys(const CExoString& seed = "");
    CExoString GetCryptoKxPublicKeyBase64() const;

#ifdef NWN_CLASS_EXTENSION_CExoNet
    NWN_CLASS_EXTENSION_CExoNet
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoNet)
#endif
