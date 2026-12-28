#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CExoString.hpp"
#include "CNetConnectionId.hpp"
#include "CNetInstance.hpp"
#include "CNetPeer.hpp"

struct CBaseExoApp;
struct CExoNet;
struct CNetLayerInternal;
struct CNetLayerPlayerInfo;
struct CNetLayerSessionInfo;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetLayer)
#endif

struct CNetLayer
{
    const CNetInstance m_nInstance;
    CNetLayerInternal* m_pcNetLayerInternal;

    static const uint32_t PERMISSION_UNKNOWN;
    static const uint32_t SEND_LOW_PRIORITY;
    static const uint32_t SEND_FLUSH_CACHE;
    static const uint32_t SEND_COMPRESSED_DATA;
    static const uint32_t SEND_COMPRESSED_BY_NETLAYER;
    static const uint32_t SEND_SINGLE_RECIPIENT;
    static const uint32_t MAX_PLAYERS;
    static const uint32_t DEFAULT_PLAYERS;
    static const uint32_t PLAYERID_INVALIDID;
    static const uint32_t PLAYERID_ALL_CLIENTS;
    static const uint32_t PLAYERID_SERVER;
    static const uint32_t PLAYERID_ALL_PLAYERS;
    static const uint32_t PLAYERID_ALL_GAMEMASTERS;
    static const uint32_t PLAYERID_ALL_SERVERADMINS;
    static const uint32_t APPLICATION_CLIENT;
    static const uint32_t APPLICATION_SERVER;
    static const uint8_t CONNECT_ERR_UNKNOWN;
    static const uint8_t CONNECT_ERR_SERVER_VERSIONMISMATCH;
    static const uint8_t CONNECT_ERR_PASSWORD_INCORRECT;
    static const uint8_t CONNECT_ERR_SERVER_NOT_MULTIPLAYER;
    static const uint8_t CONNECT_ERR_SERVER_FULL;
    static const uint8_t CONNECT_ERR_PLAYER_NAME_IN_USE;
    static const uint8_t CONNECT_ERR_PLAYER_NAME_REFUSED;
    static const uint8_t CONNECT_ERR_REPLY_TIMEOUT;
    static const uint8_t CONNECT_ERR_CD_KEY_IN_USE;
    static const uint8_t CONNECT_ERR_BANNED;
    static const uint8_t CONNECT_ERR_EXPANSION_PACK_WRONG;
    static const uint8_t CONNECT_ERR_CDKEY_UNAUTHORIZED;
    static const uint8_t CONNECT_ERR_DM_CONNECTION_REFUSED;
    static const uint8_t CONNECT_ERR_ADMIN_CONNECTION_REFUSED;
    static const uint8_t CONNECT_ERR_LANGUAGE_VERSIONMISMATCH;
    static const uint8_t CONNECT_ERR_MASTERSERVER_CD_IN_USE;
    static const uint8_t CONNECT_ERR_LOGIN_DENIED_MASTERSERVER_NOT_RESPONDING;
    static const uint8_t CONNECT_ERR_DEFAULT_PLAYER_NAME_MISSING;
    static const uint8_t CONNECT_ERR_CRYPTO_HANDSHAKE_FAILED;
    static const uint8_t CONNECTTYPE_PLAYER;
    static const uint8_t CONNECTTYPE_GAMEMASTER;
    static const uint8_t CONNECTTYPE_SERVERADMIN;
    static const uint8_t CONNECTTYPE_FAILEDPASSWORD;
    static const uint32_t DEFAULT_UDP_SERVER_PORT;
    static const uint32_t UDP_SERVER_PORT_ENUMERATION_START;
    static const uint32_t UDP_SERVER_PORT_ENUMERATION_END;
    static const uint32_t ADDRESS_TRANSLATION_PENDING;
    static const uint32_t ENUMERATE_SESSIONS_SECTION_FAVORITES;
    static const uint32_t ENUMERATE_SESSIONS_SECTION_HISTORY;
    static const uint32_t ENUMERATE_SESSIONS_SECTION_INTERNET;
    static const uint32_t ENUMERATE_SESSIONS_SECTION_BUDDIES;

    CNetLayer(CNetInstance);
    ~CNetLayer();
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
    BOOL SetGameMasterPassword(CExoString sGameMasterPassowrd);
    CExoString GetServerAdminPassword();
    BOOL SetServerAdminPassword(CExoString sServerAdminPassword);
    BOOL EndServerMode();
    BOOL GetServerConnected();
    CNetLayerPlayerInfo* GetPlayerInfo(uint32_t nPlayerId);
    CExoString GetPlayerAddress(uint32_t nPlayerId, BOOL bIncludePort = false);
    BOOL GetPlayerAddressRelayed(uint32_t nPlayerId);
    BOOL DisconnectPlayer(uint32_t nPlayerId, uint32_t nStrRef = 5838, BOOL bCDAuthFail = true, const CExoString& reason = "");
    uint32_t GetDisconnectStrref();
    void SetDisconnectStrref(uint32_t nStrref);
    CExoString GetDisconnectReason();
    void SetDisconnectReason(const CExoString& sReason);
    void StartAddressTranslation(const CExoString& sInternetAddress);
    BOOL GetAddressTranslationResult(const CExoString& sInternetAddress, CExoArrayList<uint32_t>& nIPv4);
    void EndAddressTranslation(const CExoString& sInternetAddress);
    BOOL StartEnumerateSessions(uint32_t * nMaxSessionsInSection, BOOL bEnumerateSpecificSession = false, const CNetPeer cOnlyPeer = CNetPeer {}, BOOL bEnumerateLocalOnly = true);
    BOOL StartEnumerateSessions(uint32_t nMaxSessionsInEverySection, BOOL bEnumerateSpecificSession = false, const CNetPeer cOnlyPeer = CNetPeer {}, BOOL bEnumerateLocalOnly = true);
    BOOL StartEnumerateSessionsSection(uint32_t nEnumerateSection, uint32_t nSize, CExoString* sServerListToEnumerate);
    BOOL EnumerateSessionsLoop();
    BOOL GetAnySessionsEnumerated();
    BOOL EndEnumerateSessionsSection(uint32_t nEnumerateSection);
    BOOL EndEnumerateSessions();
    void CleanUpEnumerateSpecific();
    uint32_t GetSessionSectionStart(uint32_t sectionSectionId);
    void SetupConnectIdentity(const CExoString& sPlayerName, int32_t nPlayerLanguage, uint32_t nConnectionType, const CExoString& sCDKey, const CExoString& sLegacyCDKey);
    BOOL StartConnectToSession(uint32_t nSessionId, const CExoString& sPlayerName, int32_t nPlayerLanguage, const CExoString& sPassword, uint32_t nTimeOut, uint32_t nConnectionType, const CExoString& sCDKey, const CExoString& sLegacyCDKey, const CExoString& expectCryptoPublicKeyBase64 = "");
    BOOL RequestExtendedServerInfo(uint32_t nSessionId, BOOL bGetInfo = true, BOOL bGetPing = true);
    BOOL RequestServerDetails(uint32_t nConnectionId);
    BOOL StartPing(uint32_t nSessionId);
    BOOL EndPing(uint32_t nSessionId);
    void SetSessionInfoChanged(uint32_t nSessionId, BOOL bHasChanged);
    BOOL GetSessionInfoChanged(uint32_t nSessionSection);
    void ClearSessionInfoChanged(uint32_t nSessionSection);
    uint32_t GetSessionMaxPlayers();
    void SetSessionMaxPlayers(uint32_t nMaxPlayers);
    CExoString GetSessionName();
    void SetSessionName(CExoString sSessionName);
    uint32_t GetUDPPort();
    CNetLayerSessionInfo* GetSessionInfo(uint32_t nSession);
    BOOL EndConnectToSession();
    uint32_t GetConnectionError();
    BOOL GetClientConnected();
    uint32_t GetLocalPrivileges(uint32_t nConnectType);
    BOOL DisconnectFromSession();
    BOOL DropConnectionToServer();
    BOOL IsConnectedToLocalhost();
    void ProcessReceivedFrames(BOOL bProcessReceivedMessage = true);
    BOOL SendMessageToPlayer(uint32_t nPlayerId, uint8_t* pData, uint32_t nSize, uint32_t nFlags);
    BOOL SendMessageToAddress(CNetConnectionId nConnectionId, uint8_t* pData, uint32_t nSize);
    BOOL UpdateStatusLoop(uint32_t nApplicationType);
    CNetPeer GetPlayerAddressData(CNetConnectionId nConnectionId);
    void StoreMessage(uint8_t* pData, uint32_t nMsgLength);
    BOOL GetGameMasterPermision() const;
    void SetGameMasterPermission(BOOL state);
    class CExoNet* GetExoNet();
    CExoString GetServerNetworkAddress();
    void SetCurrentMasterServerInternetAddress(const CNetPeer& peer);
    void ShutDownClientInterfaceWithReason(uint32_t nReason, const CExoString& sReason = "");
    void SetMstServerPassword(CExoString szTemp);
    BOOL PlayerIdToConnectionId(uint32_t nPlayerId, CNetConnectionId* nConnectionId);
    BOOL GetAnyWindowBehind();
    BOOL OpenStandardConnection(int32_t nConnectionToUse, CExoString sHostName, int32_t nPort);
    int32_t GetMessageFromStandardConnection(int32_t* nConnectionFrom, char** pMessage, int32_t* nSize);
    BOOL SendMessageToStandardConnection(int32_t nConnectionTo, char* pmessage, int32_t nSize);
    BOOL CloseStandardConnection(int32_t nConnectonToClose);
    void SetConnectionsDisallowed(BOOL bDisallowLoginWhileMasterServerIsDown);
    BOOL GetConnectionsMustBeValidated();
    void SetConnectionsMustBeValidated(BOOL bValidateLoginWhileMasterServerIsNotResponding);
    BOOL GetEnumerateSpecificOverRelay();
    void SetEnumerateSpecificOverRelay(BOOL state, const char * relayToken);
    CExoString GetRouterPortMapDescription();
    BOOL ServerSatisfiesBuild(int32_t nBuild, int32_t nRevision, int32_t nPostfix);

#ifdef NWN_CLASS_EXTENSION_CNetLayer
    NWN_CLASS_EXTENSION_CNetLayer
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetLayer)
#endif
