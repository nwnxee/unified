#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CExoString.hpp"
#include "CResRef.hpp"
#include "ExponentialSmoother.hpp"
#include "Nui_JSON_BindName.hpp"
#include "Nui_JSON_BindValue.hpp"
#include "Nui_JSON_WindowIdentifier.hpp"
#include "Nui_JSON_WindowToken.hpp"
#include "OBJECT_ID.hpp"
#include "STRREF.hpp"

struct CLastUpdateObject;
struct CLastUpdatePartyObject;
struct CNWSCreature;
struct CNWSItem;
struct CNWSObject;
struct CNWSPlayerCharSheetGUI;
struct CNWSPlayerInventoryGUI;
struct CNWSPlayerJournalQuest;
struct CNWSPlayerLastUpdateObject;
struct CNWSPlayerStoreGUI;
struct CNWSPlayerTURD;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPlayer)
#endif

struct CNWSPlayer
{
    struct NuiState
    {
        struct WindowState
        {
            using BindList = std::vector<Nui::JSON::BindName>;
            using BindMap = std::unordered_map<Nui::JSON::BindName, Nui::JSON::BindValue>;
            using WatchSet = std::unordered_set<Nui::JSON::BindName>;

            Nui::JSON::WindowToken m_token;
            Nui::JSON::WindowIdentifier m_id;
            CExoString m_eventScript;
            BindList m_bind_list;
            BindMap m_binds;
            WatchSet m_watch;
            json m_userdata;

            WindowState() {}
            explicit WindowState(Nui::JSON::WindowToken token, Nui::JSON::WindowIdentifier id, const CExoString& eventScript) : m_token(token), m_id(id), m_eventScript(eventScript) {}
        };

        using WindowTokenList = std::vector<Nui::JSON::WindowToken>;
        using WindowTokenMap = std::unordered_map<Nui::JSON::WindowToken, WindowState>;

        Nui::JSON::WindowToken m_next_token = 0;
        WindowTokenList m_window_list;
        WindowTokenMap m_windows;
        std::map<Nui::JSON::WindowIdentifier, WindowState*> m_by_id;
    };

    CExoArrayList<CLastUpdateObject*> m_lstActiveObjectsLastUpdate;
    CExoArrayList<CLastUpdatePartyObject*> m_lstActivePartyObjectsLastUpdate;
    int32_t m_nAreaTransitionBMP;
    CExoString m_sAreaTransitionName;
    BOOL m_bFloatyEffects;
    int32_t m_nAreas;
    OBJECT_ID* m_pAreas;
    uint32_t m_nPlayerID;
    int32_t m_nLanguage;
    uint8_t m_nLoginState;
    OBJECT_ID m_oidNWSObject;
    uint64_t m_nLastUpdatedTime;
    OBJECT_ID m_oidLastObjectControlled;
    OBJECT_ID m_oidPCObject;
    BOOL m_bIsPrimaryPlayer;
    BOOL m_bFromSaveGame;
    BOOL m_bFromTURD;
    uint32_t m_nPlayerListIndex;
    BOOL m_bPlayModuleListingCharacters;
    CNWSPlayerJournalQuest * m_pJournalQuest;
    CNWSPlayerStoreGUI * m_pStoreGUI;
    CNWSPlayerCharSheetGUI * m_pCharSheetGUI;
    CNWSPlayerInventoryGUI * m_pInventoryGUI;
    CNWSPlayerInventoryGUI * m_pOtherInventoryGUI;
    CNWSPlayerLastUpdateObject * m_pPlayerLUO;
    BOOL m_bAlwaysRun;
    uint8_t m_nCharacterType;
    CResRef m_resFileName;
    BOOL m_bCommunityNameAuthorized;
    BOOL m_bModuleInfoSucceeded;
    uint32_t m_nIFOCharacterIndex;
    BOOL m_bCutsceneState;
    BOOL m_bTargetMode;
    std::unordered_map<std::string, int32_t> m_device_properties;
    NuiState m_cNuiState;
    OBJECT_ID m_oidCameraTarget;
    OBJECT_ID m_oidDungeonMasterAvatar;
    uint8_t m_nPossessState;
    BOOL m_bWasSentITP;
    uint32_t m_nLatencyLastPingRequest = 0;
    uint32_t m_nLatencyLastPingResponse = 0;
    uint32_t m_nLatestLatency = 0;
    uint32_t m_nSmoothedLatency = 0;
    ExponentialSmoother m_cSmoothedLatency;

    CNWSPlayer(uint32_t nPlayerID);
    ~CNWSPlayer();
    void ClearPlayerOnDestroyGame();
    void Update();
    STRREF LoadLocalCharacter();
    STRREF LoadDMCharacter();
    STRREF LoadServerCharacter(CResRef cResRef, BOOL bSubDirChar = false);
    CNWSCreature * LoadCharacterFromIFO(uint32_t nIndex, BOOL bAreaLoaded = true, BOOL bRunPostProcess = true, BOOL bAddObjectToArray = true, BOOL bDoingCharacterCopy = false);
    void LoadTURDInfoFromIFO(uint32_t nIndex);
    BOOL GetCharacterInfoFromIFO(uint8_t & nNumClasses, int32_t * pClasses, uint8_t * pLevels, uint32_t & nXP);
    STRREF LoadCreatureData(CResRef cResRef, CNWSCreature * pCreature);
    BOOL SaveServerCharacter(BOOL bBackupPlayer = false);
    BOOL BackupServerCharacter(const CExoString & sFilename);
    STRREF ValidateCharacter(BOOL * bFailedServerRestriction);
    void ValidateCharacter_SetNormalBonusFlags(uint16_t nFeatID, BOOL & bNormalListFeat, BOOL & bBonusListFeat, uint8_t nClass);
    void StripAllInvalidItemPropertiesInInventory(CNWSCreature * pCreature);
    void StripAllInvalidItemPropertiesOnItem(CNWSItem * pItem);
    void AddDMAbilities(CNWSCreature * pCreature);
    BOOL PackCreatureIntoMessage();
    CNWSObject * GetGameObject();
    void SetGameObject(CNWSObject * pObject);
    CLastUpdateObject * GetLastUpdateObject(OBJECT_ID oidLastUpdateObject);
    void SetAreaTransitionBMP(int32_t nIndex, CExoString sString);
    CExoString GetPlayerName();
    void AllocateAreas(int32_t nAreas);
    BOOL AddArea(OBJECT_ID oidArea);
    BOOL GetIsAllowedToSave();
    void DropTURD();
    void EatTURD(CNWSPlayerTURD * pTURD);
    void CleanMyTURDs();
    CNWSPlayerLastUpdateObject * CreateNewPlayerLastUpdateObject();
    void ClearPlayerLastUpdateObject();
    BOOL PermittedToDisplayCharacterSheet(OBJECT_ID oidCreature);
    void StoreCameraSettings();
    void RestoreCameraSettings();
    BOOL SatisfiesBuild(int32_t nBuild, int32_t nRevision, int32_t nPostfix);
    BOOL GetIsDM();
    BOOL GetIsPlayerDM();
    void PossessCreature(OBJECT_ID oidTarget, uint8_t possessType);
    void HandleEchoResponse(const void* pPayload, uint32_t nSize);
    uint32_t GetNetworkLatency(bool bSmoothed = true) const;

#ifdef NWN_CLASS_EXTENSION_CNWSPlayer
    NWN_CLASS_EXTENSION_CNWSPlayer
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPlayer)
#endif
