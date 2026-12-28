#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CBaseExoApp.hpp"
#include "CExoArrayList.hpp"
#include "CExoLocString.hpp"
#include "CExoString.hpp"
#include "CNetConnectionId.hpp"
#include "CNetPeer.hpp"
#include "CResRef.hpp"
#include "CUUID.hpp"
#include "List.hpp"
#include "NWSync_Advertisement.hpp"
#include "OBJECT_ID.hpp"
#include "Support.hpp"

struct CCampaignDB;
struct CConnectionLib;
struct CExtendedServerInfo;
struct CGameObject;
struct CGameObjectArray;
struct CNWPlaceMeshManager;
struct CNWSArea;
struct CNWSAreaOfEffectObject;
struct CNWSCreature;
struct CNWSDoor;
struct CNWSEncounter;
struct CNWSItem;
struct CNWSMessage;
struct CNWSModule;
struct CNWSPlaceable;
struct CNWSPlayer;
struct CNWSSoundObject;
struct CNWSStore;
struct CNWSTrigger;
struct CNWSWaypoint;
struct CNetLayer;
struct CServerAIMaster;
struct CServerExoAppInternal;
struct CServerInfo;
struct CWorldTimer;

namespace NWSync {
    struct AdvertLUT;
}

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CServerExoApp)
#endif

struct CServerExoApp : CBaseExoApp
{
    CServerExoAppInternal * m_pcExoAppInternal;

    CServerExoApp();
    virtual ~CServerExoApp();
    virtual BOOL AdmitNetworkAddress(CExoString sAddress);
    virtual BOOL SetNetworkAddressBan(CExoString sAddress, BOOL bBanPlayer);
    virtual BOOL AdmitPlayerName(CExoString sPlayerName);
    virtual void PlayerListChange(uint32_t nPlayerId, BOOL bEnter, BOOL bPrimaryPlayer = false);
    void VomitServerOptionsToLog();
    virtual BOOL ContinueMessageProcessing();
    void RemovePCFromWorld(CNWSPlayer* pPlayer);
    void Shutdown(BOOL bWarnLocals, BOOL bFromMessage = false);
    virtual class CServerInfo * GetServerInfo();
    virtual CExoLocString GetModuleDescription();
    virtual void GetExtendedServerInfo(class CExtendedServerInfo* pInfo);
    CNWSModule * GetModule();
    CExoString GetModuleName();
    BOOL SaveGame(uint32_t nSlot, CExoString & sSaveName, CExoString & sModuleName, CNWSPlayer * pPlayer = nullptr, BOOL bAutoSave = false, CExoString & sOverwriteName = g_sDefaultOverwriteName);
    BOOL LoadGame(uint32_t nSlot, CExoString & sSaveName, CExoString & sModuleName, CNWSPlayer * pPlayer = nullptr);
    BOOL StartNewModule(CExoString & sModuleName);
    void SetMoveToModulePending(BOOL bPending);
    BOOL GetMoveToModulePending();
    void SetEndGamePending(BOOL bPending);
    void SetEndGameString(CExoString & sMovieName);
    void SetMoveToModuleString(CExoString & sModName);
    CExoString GetMoveToModuleString();
    void SetLoadingModule(BOOL bLoading);
    BOOL GetLoadingModule();
    void SetImportingChar(BOOL bImporting);
    BOOL GetImportingChar();
    void SetAutoSavePending(BOOL bPending);
    BOOL GetAutoSavePending();
    BOOL ExportAllPlayers();
    BOOL GetExportCharacterPending();
    void SetExportCharacterPending(BOOL bPending);
    void AddExportPlayersCharacterRequest(OBJECT_ID oid);
    const CExoArrayList<OBJECT_ID>& GetExportPlayersCharacterRequests();
    void ClearExportPlayerCharacterRequests();
    BOOL LoadCharacterStart(uint8_t nType, CNWSPlayer * pPlayer, CResRef cResRef, void * pCharData = nullptr, uint32_t nSize = 0);
    BOOL LoadCharacterFinish(CNWSPlayer * pPlayer, BOOL bUseSaveGameCharacter = false, BOOL bUseStateDataInSaveGame = false);
    BOOL LoadPrimaryPlayer(CNWSPlayer * pPlayer);
    CGameObjectArray * GetObjectArray();
    CGameObject * GetGameObject(OBJECT_ID nObjectID);
    CNWSStore * GetStoreByGameObjectID(OBJECT_ID nObjectID);
    CNWSItem * GetItemByGameObjectID(OBJECT_ID nObjectID);
    CNWSCreature * GetCreatureByGameObjectID(OBJECT_ID nObjectID);
    CNWSModule * GetModuleByGameObjectID(OBJECT_ID nObjectID);
    CNWSArea * GetAreaByGameObjectID(OBJECT_ID nObjectID);
    CNWSTrigger * GetTriggerByGameObjectID(OBJECT_ID nObjectID);
    CNWSPlaceable * GetPlaceableByGameObjectID(OBJECT_ID nObjectID);
    CNWSDoor * GetDoorByGameObjectID(OBJECT_ID nObjectID);
    CNWSAreaOfEffectObject * GetAreaOfEffectByGameObjectID(OBJECT_ID nObjectID);
    CNWSWaypoint * GetWaypointByGameObjectID(OBJECT_ID nObjectID);
    CNWSEncounter * GetEncounterByGameObjectID(OBJECT_ID nObjectID);
    CNWSSoundObject * GetSoundObjectByGameObjectID(OBJECT_ID nObjectID);
    uint32_t GetPlayerIDByGameObjectID(OBJECT_ID nObjectID);
    int32_t GetPlayerLanguage(uint32_t nPlayerID);
    int32_t GetModuleLanguage();
    CServerAIMaster * GetServerAIMaster();
    const CExoArrayList<CNWSPlayer*> & GetPlayerList();
    class CNWSMessage * GetNWSMessage();
    virtual CNetLayer * GetNetLayer();
    class CNWPlaceMeshManager * GetPlaceMeshManager();
    int16_t GetServerMode();
    void SetDebugMode(BOOL bMode);
    BOOL GetDebugMode();
    CWorldTimer * GetActiveTimer(OBJECT_ID oid = 0x7f000000);
    CWorldTimer * GetWorldTimer();
    CWorldTimer * GetTimestopTimer();
    CWorldTimer * GetPauseTimer();
    virtual void HandleMessage(uint32_t nPlayerId, uint8_t * pData, uint32_t dwSize);
    BOOL Initialize();
    BOOL UnloadModule();
    BOOL LoadModule(CExoString moduleResRef, CUUID uuidOverride, BOOL bIsSaveGame = false, CNWSPlayer * pPlayer = nullptr, int32_t sourceType = 0, const NWSync::Advertisement& ad = {});
    BOOL RunModule();
    CExoString GetPlayerListString();
    CExoString GetBannedListString();
    CExoString GetPortalListString();
    BOOL MainLoop();
    void OnCDChange();
    void OnExit();
    void OnGainFocus();
    void OnLostFocus();
    void OnVideoChange();
    void StartServices();
    void ShutdownNetLayer();
    void RestartNetLayer();
    void StopServices();
    void Uninitialize();
    void SetForceUpdate();
    BOOL SendCharacterQuery(CNWSPlayer * pPlayer);
    CNWSPlayer * GetClientObjectByObjectId(OBJECT_ID nObjectId);
    void TogglePauseState(uint8_t nState);
    BOOL GetPauseState(uint8_t nState);
    uint8_t GetActivePauseState();
    void SetPauseState(uint8_t nState, BOOL bPause);
    List<OBJECT_ID> * GetActiveExclusionList();
    void AddToExclusionList(OBJECT_ID oidExclude, uint8_t nList);
    void RemoveFromExclusionList(OBJECT_ID oidExclude, uint8_t nList);
    BOOL IsOnActiveExclusionList(OBJECT_ID oidExclude);
    BOOL GetIsControlledByPlayer(OBJECT_ID oidObject);
    CNWSPlayer * GetClientObjectByPlayerId(uint32_t nPlayerId);
    BOOL ValidatePlayerLogin(void * pPlayer);
    void MovePlayerToArea(void * pPlayer);
    void InitiateModuleForPlayer(void * pPlayer);
    virtual void ShutDownToMainMenu();
    virtual class CExtendedServerInfo* GetExtendedServerInfo();
    virtual CConnectionLib* GetConnectionLib();
    CCampaignDB * GetCampaignDB();
    CNetPeer GetPlayerAddressData(CNetConnectionId nConnectionId);
    virtual float GetFPS();
    BOOL GetFactionOfObject(OBJECT_ID oObject, int32_t * nFaction);
    uint32_t ResolvePlayerByFirstName(const CExoString & sName);
    virtual BOOL GetMultiplayerEnabled();
    void SetReloadModuleWhenEmpty(BOOL bReloadModuleWhenEmpty);
    BOOL GetReloadModuleWhenEmpty();
    int32_t GetDifficultyOption(int32_t nOption);
    void AddCharListRequest(uint32_t nPlayerId);
    virtual uint32_t GetApplicationId();
    virtual void SetApplicationIdsMatch(BOOL b);
    BOOL IsOnExclusionList(OBJECT_ID oidTarget);
    void AddIPToBannedList(CExoString sIP);
    void AddPlayerNameToBannedList(CExoString sPlayerName);
    void AddCDKeyToBannedList(CExoString sKey);
    void RemoveIPFromBannedList(CExoString sIP);
    void RemovePlayerNameFromBannedList(CExoString sPlayerName);
    void RemoveCDKeyFromBannedList(CExoString sKey);
    virtual BOOL GetIsIPOnBannedList(CExoString sIP);
    virtual BOOL GetIsPlayerNameOnBannedList(CExoString sPlayerName);
    virtual BOOL GetIsCDKeyOnBannedList(CExoString sKey);
    virtual void HandleOldServerVaultMigration(CExoString sClientCDKey, CExoString sClientLegacyCDKey, CExoString sPlayerName);
    virtual BOOL IsPlayerNameSticky();
    virtual BOOL CheckStickyPlayerNameReserved(CExoString sClientCDKey, CExoString sClientLegacyCDKey, CExoString sPlayerName, int32_t nConnectionType);
    OBJECT_ID GetFirstPCObject();
    OBJECT_ID GetNextPCObject();
    virtual void PushMessageOverWall(uint8_t * pData, uint32_t nMsgLength);
    virtual BOOL GetIsMultiPlayer();
    virtual CExoString GetCDKey();
    void SetGamePostedToInternet(BOOL b);
    BOOL GetGamePostedToInternet();
    BOOL StripColorTokens(CExoString & sInput);
    virtual void SetWeGotDisconnected();
    BOOL GetCreatureDeathLogging();
    void SetCreatureDeathLogging(BOOL);
    uint32_t GetClientsRequiredToDisableCPUSleep();
    BOOL GetStickyCombatModesEnabled();
    void SetStickyCombatModesEnabled(BOOL v);
    int32_t GetAttackBonusLimit();
    void SetAttackBonusLimit(int32_t newLimit, BOOL isModuleOverride = false);
    int32_t GetDamageBonusLimit();
    void SetDamageBonusLimit(int32_t newLimit, BOOL isModuleOverride = false);
    int32_t GetSavingThrowBonusLimit();
    void SetSavingThrowBonusLimit(int32_t newLimit, BOOL isModuleOverride = false);
    int32_t GetAbilityBonusLimit();
    void SetAbilityBonusLimit(int32_t newLimit, BOOL isModuleOverride = false);
    int32_t GetAbilityPenaltyLimit();
    void SetAbilityPenaltyLimit(int32_t newLimit, BOOL isModuleOverride = false);
    int32_t GetSkillBonusLimit();
    void SetSkillBonusLimit(int32_t newLimit, BOOL isModuleOverride = false);
    CExoString GetHostedPublicInternetAddressAndPort();
    NWSync::AdvertLUT& GetNWSyncAdvertLUT();
    void SetGameObjectUpdateIntervalTarget(int target);
    void SetGameObjectUpdateIntervalTargetLoading(int target);
    void SetGameObjectUpdateMessageLimit(int target);
    void SetGameObjectUpdateMessageLimitLoading(int target);

#ifdef NWN_CLASS_EXTENSION_CServerExoApp
    NWN_CLASS_EXTENSION_CServerExoApp
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CServerExoApp)
#endif
