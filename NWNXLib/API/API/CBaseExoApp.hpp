#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLocString.hpp"
#include "CExoString.hpp"

struct CConnectionLib;
struct CExtendedServerInfo;
struct CNetLayer;
struct CServerInfo;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CBaseExoApp)
#endif

struct CBaseExoApp
{
    virtual BOOL AdmitNetworkAddress(CExoString sAddress) = 0;
    virtual BOOL AdmitPlayerName(CExoString sPlayerName) = 0;
    virtual BOOL SetNetworkAddressBan(CExoString sAddress, BOOL bBanPlayer) = 0;
    virtual void PlayerListChange(uint32_t nPlayerId, BOOL bEnter, BOOL bPrimaryPlayer = false) = 0;
    virtual void HandleMessage(uint32_t nPlayerId, uint8_t * pData, uint32_t dwSize) = 0;
    virtual float GetFPS() = 0;
    virtual BOOL ContinueMessageProcessing() = 0;
    virtual class CNetLayer* GetNetLayer() = 0;
    virtual void ShutDownToMainMenu() = 0;
    virtual BOOL GetMultiplayerEnabled() = 0;
    virtual class CExtendedServerInfo* GetExtendedServerInfo() = 0;
    virtual class CConnectionLib* GetConnectionLib() = 0;
    virtual class CServerInfo* GetServerInfo() = 0;
    virtual void GetExtendedServerInfo(class CExtendedServerInfo* pInfo) = 0;
    virtual CExoLocString GetModuleDescription() = 0;
    virtual uint32_t GetApplicationId() = 0;
    virtual void SetApplicationIdsMatch(BOOL b) = 0;
    virtual BOOL GetIsIPOnBannedList(CExoString sIP) = 0;
    virtual BOOL GetIsPlayerNameOnBannedList(CExoString sPlayerName) = 0;
    virtual BOOL GetIsCDKeyOnBannedList(CExoString sKey) = 0;
    virtual void HandleOldServerVaultMigration(CExoString sClientCDKey, CExoString sClientLegacyCDKey, CExoString sPlayerName) = 0;
    virtual BOOL IsPlayerNameSticky() = 0;
    virtual BOOL CheckStickyPlayerNameReserved(CExoString sClientCDKey, CExoString sClientLegacyCDKey, CExoString sPlayerName, int32_t nConnectionType) = 0;
    virtual void PushMessageOverWall(uint8_t * pData, uint32_t nMsgLength) = 0;
    virtual BOOL GetIsMultiPlayer() = 0;
    virtual CExoString GetCDKey() = 0;
    virtual void SetWeGotDisconnected() = 0;

#ifdef NWN_CLASS_EXTENSION_CBaseExoApp
    NWN_CLASS_EXTENSION_CBaseExoApp
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CBaseExoApp)
#endif
