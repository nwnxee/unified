#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CExoLinkedList.hpp"
#include "CExoString.hpp"
#include "CNetConnectionId.hpp"
#include "CNetInstance.hpp"
#include "CNetLayerPlayerInfo.hpp"
#include "CNetLayerWindow.hpp"
#include "CNetPeer.hpp"
#include "DataViewStreamRef.hpp"
#include "NWSync_Advertisement.hpp"
#include "RelayModeChange.hpp"

struct CBaseExoApp;
struct CExoNet;
struct CExoNetExtendableBuffer;
struct CNetLayerSessionInfo;
struct DataViewStream;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetLayerInternal)
#endif

struct CNetLayerInternal
{
    struct IntendedConnectionData
    {
        uint8_t m_nConnectionType;
        int32_t m_nPlayerLanguage;
        CExoString m_sPlayerName;
        CExoString m_sCDKey;
        CExoString m_sLegacyCDKey;
    };

    enum class KXPacket
    {
        InvalidateAndDrop = 0,
        Establish = 1,
        Exchange = 2,
        CompleteOneSide = 3,
        ClientIdentity = 4
    };

    const CNetInstance m_nInstance;
    IntendedConnectionData m_pConnectData;
    CExoString m_sConnectExpectCryptoPublicKeyBase64;
    CBaseExoApp* m_pcExoApp;
    CExoNet* m_pcExoNet;
    BOOL m_bInitialized;
    CNetLayerWindow m_aWindows[255];
    CNetLayerPlayerInfo m_pcPlayerInfo[255];
    CExoNetExtendableBuffer* m_pebFrameStorage;
    uint8_t m_pCompressBuffer[20971520];
    uint8_t m_pDecompressBuffer[20971520];
    uint32_t m_nCRC32[256];
    uint8_t m_pPacketizeBuffer[960];
    BOOL m_bServerMode;
    CExoString m_sSessionName;
    CExoString m_sPlayerPassword;
    CExoString m_sGameMasterPassword;
    CExoString m_sServerAdminPassword;
    uint32_t m_nSessionMaxPlayers;
    BOOL m_bEnumerateSessions;
    BOOL m_bEnumerateSpecific;
    BOOL m_bEnumerateSpecificOverRelay;
    char m_pEnumerateSpecificOverRelayToken[6];
    BOOL m_bEnumerateLocal;
    uint32_t m_nLastEnumerateSessions;
    uint32_t m_nLastEnumerateSessionsList;
    uint32_t m_nLastPurgeConnections;
    BOOL m_bEnumerateSessionsPerFrame;
    CNetLayerSessionInfo* m_pcSessionInfo;
    uint32_t m_nMaxSessionCnt[5];
    uint32_t m_nSessionInfoSize;
    uint32_t m_nSessionInfoSectionSize[5];
    BOOL m_bSessionInfoChanged[5];
    BOOL m_bConnected;
    int32_t m_nServerBuildVersion;
    int32_t m_nServerPatchRevision;
    int32_t m_nServerPatchPostfix;
    BOOL m_bConnectToSession;
    CExoString m_sConnectPassword;
    uint32_t m_nConnectType;
    BOOL m_bConnectReplyReceived;
    BOOL m_bConnectReplyValue;
    uint32_t m_nConnectReplyErrorCode;
    CNetConnectionId m_nConnectConnectionId;
    uint32_t m_nConnectTimeout;
    uint32_t m_nServerWindow;
    uint32_t m_nClientPermittedPlayer;
    uint32_t m_nClientPermittedGameMaster;
    uint32_t m_nClientPermittedServerAdmin;
    CExoLinkedList<CExoString> m_lBadPasswordAttempts;
    uint32_t m_nDisconnectStrref;
    CExoString m_sDisconnectReason;
    uint32_t m_nFavListSize;
    CExoString* m_asFavList;
    uint32_t m_nFavListEnumerated;
    uint32_t m_nFavListFramesToNextEnumeration;
    uint32_t m_nHistListSize;
    CExoString* m_asHistList;
    uint32_t m_nHistListEnumerated;
    uint32_t m_nHistListFramesToNextEnumeration;
    uint32_t m_nBuddyListSize;
    CExoString* m_asBuddyList;
    uint32_t m_nBuddyListEnumerated;
    uint32_t m_nBuddyListFramesToNextEnumeration;
    uint32_t m_nInternetListSize;
    CExoString* m_asInternetList;
    uint32_t m_nInternetListEnumerated;
    uint32_t m_nInternetListFramesToNextEnumeration;
    uint32_t m_nMaxSlidingWindow;
    CExoString m_sMstServerPassword;
    uint32_t m_nSinglePlayerSlidingWindow;
    int32_t m_nLanguage;
    BOOL m_bAnyWindowHasQueuedMessages;
    BOOL m_bDisallowLoginWhileMasterServerIsNotResponding;
    BOOL m_bValidateLoginWhileMasterServerIsNotResponding;
    CNetPeer m_cSpecificInternetAddress;

    static const uint32_t COMPRESS_BUFFERSIZE;
    static const uint32_t MESSAGE_MINIMUM_COMPRESS_SIZE;
    static const uint32_t MESSAGE_COMPRESSION_LEVEL;
    static const uint32_t ENUM_SESSIONS_INTERVAL;
    static const uint32_t ENUM_SESSIONS_LIST_INTERVAL;
    static const uint32_t PURGE_CONNECTIONS_INTERVAL;
    static const uint32_t CONNECTION_PENDING;
    static const uint32_t SLIDING_WINDOW_INVALIDID;
    static const uint32_t TIME_PURGE_ADDRESSES;
    static const uint8_t AUTH_REASON_MSTSERVER;

    CNetLayerInternal(CNetInstance);
    ~CNetLayerInternal();
    BOOL Initialize(CBaseExoApp* pcExoApp);
    class CBaseExoApp* GetExoApp();
    BOOL ShutDown();
    BOOL StartUDP(uint32_t nPort);
    BOOL EndUDP();
    void SetServerLanguage(int32_t nLanguage);
    BOOL StartServerMode(CExoString sSessionName, uint32_t nMaxPlayers);
    BOOL GetPasswordRequired();
    CExoString GetPlayerPassword();
    BOOL SetPlayerPassword(CExoString sPlayerPassword);
    CExoString GetGameMasterPassword();
    BOOL SetGameMasterPassword(CExoString sGameMasterPassword);
    CExoString GetServerAdminPassword();
    BOOL SetServerAdminPassword(CExoString sServerAdminPassword);
    BOOL EndServerMode();
    BOOL GetServerConnected();
    CExoString GetPlayerAddress(uint32_t nPlayerId, BOOL bIncludePort = false);
    BOOL GetPlayerAddressRelayed(uint32_t nPlayerId);
    BOOL DisconnectPlayer(uint32_t nPlayerId, uint32_t nStrRef = 5838, BOOL bSendBNDP = true, BOOL bCDAuthFail = true, const CExoString& reason = "");
    void StartAddressTranslation(const CExoString& sInternetAddress);
    BOOL GetAddressTranslationResult(const CExoString& sInternetAddress, CExoArrayList<uint32_t>& nIPv4);
    void EndAddressTranslation(const CExoString& sInternetAddress);
    BOOL StartEnumerateSessions(uint32_t * nMaxSessionsInSection, BOOL bEnumerateSpecificSession, const CNetPeer cOnlyPeer, BOOL bEnumerateLocalOnly);
    BOOL StartEnumerateSessionsSection(uint32_t nEnumerateSection, uint32_t nSize, CExoString* sServerListToEnumerate);
    BOOL EndEnumerateSessionsSection(uint32_t nEnumerateSection);
    BOOL EnumerateSessionsLoop();
    uint32_t GetSessionSectionStart(uint32_t nSessionIndex);
    uint32_t GetSessionSection(uint32_t nSessionId);
    void ResetEnumerateSessionsList(uint8_t nEnumerateType);
    BOOL SendBNESDirectMessageToAddress(CExoString sAddress, uint8_t nEnumerateType);
    uint32_t EnumerateSessionsList(uint8_t nEnumerateType);
    BOOL EndEnumerateSessions();
    void CleanUpEnumerateSpecific();
    void SetupConnectIdentity(const CExoString& sPlayerName, int32_t nPlayerLanguage, uint32_t nConnectionType, const CExoString& sCDKey, const CExoString& sLegacyCDKey);
    BOOL StartConnectToSession(uint32_t nSessionId, const CExoString& sPlayerName, int32_t nPlayerLanguage, const CExoString& sPassword, uint32_t nTimeout, uint32_t nConnectionType, const CExoString& sCDKey, const CExoString& sLegacyCDKey, const CExoString& expectCryptoPublicKeyBase64);
    BOOL RequestExtendedServerInfo(uint32_t nSessionId, BOOL bGetInfo = true, BOOL bGetPing = true);
    BOOL StartPing(uint32_t nSessionId);
    BOOL EndPing(uint32_t nSessionId);
    CNetLayerSessionInfo* GetSessionInfo(uint32_t nSession);
    BOOL EndConnectToSession();
    uint32_t GetConnectionError();
    uint32_t GetLocalPrivileges(uint32_t nConnectType);
    BOOL DisconnectFromSession();
    BOOL DropConnectionToServer();
    BOOL IsConnectedToLocalhost();
    void SetPlayerConnected(uint32_t nPlayerId);
    BOOL SendMessageToPlayer(uint32_t nPlayerId, uint8_t* pData, uint32_t nSize, uint32_t nFlags);
    void ProcessReceivedFrames(BOOL bProcessReceivedMessages = true);
    BOOL UpdateStatusLoop(uint32_t nApplicationType);
    BOOL UncompressMessage(uint32_t nPlayerId, uint8_t* pData, uint32_t nSize);
    BOOL NonWindowMessages(CNetConnectionId nConnectionId, uint8_t* pData, uint32_t nSize) noexcept;
    void SendBNDMMessage(CNetConnectionId nConnectionId = CNetConnectionId::INVALID);
    void SendBNDPMessage(uint32_t nPlayerId, uint32_t nStrRef = 5838, const CExoString& reason = "");
    BOOL SendBNKAnyMessage(CNetConnectionId nConnectionId, KXPacket nPacket, const uint8_t* pPacket);
    BOOL HandleBNK1Message(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNK2Message(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNK3Message(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNK4Message(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNK0Message(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNCSMessage(CNetConnectionId nConnectionId, uint8_t nConnectionType, int32_t nPlayerLanguage, const CExoString& sPlayerName, const CExoString& sCDKey, const CExoString& sLegacyCDKey);
    BOOL HandleBNCSMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNCRMessage(CNetConnectionId nConnectionId, uint8_t nRejection, uint32_t nPlayerWindow = 0);
    BOOL HandleBNCRMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNVSMessage(const CExoString& sCDKeyResponse, const CExoString& sMSTPasswordResponse, const CExoString& sGamePasswordResponse = "");
    BOOL HandleBNVSMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNVRMessage(CNetConnectionId nConnectionId, uint8_t nRejection);
    BOOL HandleBNVRMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNESMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNERMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNXIMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNXRMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNLMMessage(uint32_t nSessionId, uint32_t nMessageNo);
    BOOL HandleBNLMMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNLRMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL SendBNDSMessage(uint32_t nConnectionId);
    BOOL HandleBNDSMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNDRMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNDMMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL HandleBNDPMessage(CNetConnectionId nConnectionId, const DataViewStreamRef& cData);
    BOOL ConnectionIdToSlidingWindow(CNetConnectionId nConnectionId, uint32_t* nSlidingWindow);
    BOOL PlayerIdToSlidingWindow(uint32_t nPlayerId, uint32_t* nSlidingWindow);
    BOOL PlayerIdToConnectionId(uint32_t nPlayerId, CNetConnectionId* nConnectionId);
    BOOL SetSlidingWindow(CNetConnectionId nConnectionId, uint32_t* nSlidingWindow);
    BOOL SendMessageToAddress(CNetConnectionId nConnectionId, uint8_t* pData, uint32_t nSize);
    BOOL PurgeConnections();
    CExoString GetServerNetworkAddress();
    uint32_t GetServerPlayerCount();
    BOOL FindPlayerName(CExoString sPlayerName, CNetConnectionId nConnectionId);
    BOOL GetWindowSendIdByReceiveId(CNetConnectionId nReceiveConnectionId, CNetConnectionId* nSendConnectionId);
    void SetCurrentMasterServerInternetAddress(const CNetPeer& peer);
    void ShutDownClientInterfaceWithReason(uint32_t nReason, const CExoString& sReason = "");
    void CRCBuildTable();
    uint32_t CRCBlock(uint8_t* pData, uint32_t nSize);
    void CRCEncodeFrame(uint8_t* pData, uint32_t nSize);
    BOOL CRCVerifyFrame(uint8_t* pData, uint32_t nSize);
    BOOL PlacePacketInSendQueues(uint32_t nSlidingWindow, BOOL bHighPriority, uint8_t* pData, uint32_t nSize, BOOL bWindowHoldBuffer);
    uint32_t ConnectToSessionLoop();
    BOOL PacketizeSendMessageToPlayer(uint32_t nPlayerId, uint8_t* pData, uint32_t nSize, uint32_t nFlags);
    BOOL PacketizeSmallMessageToPlayer(uint32_t nPlayerId, uint8_t* pData, uint32_t nSize, uint32_t nFlags);
    void SetSessionInfoChanged(uint32_t nSessionId, BOOL bHasChanged);
    void ClearSessionInfoChanged(uint32_t nSessionSection);
    uint32_t GetSessionMaxPlayers();
    void SetSessionMaxPlayers(uint32_t nMaxPlayers);
    CExoString GetSessionName();
    void SetSessionName(CExoString sSessionName);
    uint32_t GetUDPPort();
    CNetPeer GetPlayerAddressData(CNetConnectionId nConnectionId);
    CNetConnectionId SetNetworkAddressData(const CNetPeer& peer, RelayModeChange relayMode = RelayModeNoChange, const char * relayToken = nullptr);
    BOOL SendDirectMessage(CNetConnectionId nConnectionId, uint8_t* pData, uint32_t nMsgLength, uint32_t nPort);
    void StoreMessage(uint8_t* pData, uint32_t nMsgLength);
    BOOL OpenStandardConnection(int32_t nConnectionToUse, CExoString sHostName, int32_t nPort);
    int32_t GetMessageFromStandardConnection(int32_t* nConnectionFrom, char** pMessage, int32_t* nSize);
    BOOL SendMessageToStandardConnection(int32_t nConnectionTo, char* pmessage, int32_t nSize);
    BOOL CloseStandardConnection(int32_t nConnectonToClose);
    BOOL ValidatePlayerAgainstLastSuccessfulLogin(CExoString sPlayerName, CExoString sPublicCDKey);
    CExoString GetRouterPortMapDescription();
    NWSync::Advertisement GetAdvertisedNWSyncData() const;
    BOOL ServerSatisfiesBuild(int32_t nBuild, int32_t nRevision, int32_t nPostfix);
    void CheckMasterServerTimeouts();
    void SetSteamLobbyMetaData(CNetConnectionId nConnectionId);
    uint32_t GetSessionSectionSize(uint32_t sectionType);

#ifdef NWN_CLASS_EXTENSION_CNetLayerInternal
    NWN_CLASS_EXTENSION_CNetLayerInternal
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetLayerInternal)
#endif
