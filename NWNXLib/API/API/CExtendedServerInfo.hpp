#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"

struct CNetLayerSessionInfo;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExtendedServerInfo)
#endif

struct CExtendedServerInfo
{
    BOOL m_bPasswordRequired;
    uint8_t m_nMinLevel;
    uint8_t m_nMaxLevel;
    uint8_t m_nPlayerCount;
    uint8_t m_nMaxPlayers;
    CExoString m_sModuleName;
    BOOL m_bAllowLocalVaultChars;
    BOOL m_bPauseAndPlay;
    BOOL m_bMultiplayerEnabled;
    uint8_t m_nPVPSetting;
    CExoString m_sServerName;
    CExoString m_sModuleDescription;
    CExoString m_sGameDetails;
    CExoString m_sBuild;
    int16_t m_nGameType;
    BOOL m_bOnePartyOnly;
    BOOL m_bLegalChars;
    BOOL m_bItemRestrict;
    CExoString m_sAdvancedVersionString;

    CExtendedServerInfo()
    {
        m_bPasswordRequired = false;
        m_nMinLevel = 0xff;
        m_nMaxLevel = 0xff;
        m_nPlayerCount = 0;
        m_nMaxPlayers = 0;
        m_sModuleName = "";
        m_bAllowLocalVaultChars = true;
        m_bPauseAndPlay = false;
        m_bMultiplayerEnabled = false;
        m_nPVPSetting = 1;

        m_sModuleDescription = "";
        m_sGameDetails = "";
        m_sBuild = "";
        m_nGameType = 0;
        m_bOnePartyOnly = false;
        m_sServerName = "";

        m_bLegalChars = true;
        m_bItemRestrict = false;

        m_sAdvancedVersionString = "";
    }
    CExtendedServerInfo* operator=(class CNetLayerSessionInfo& pIn);

#ifdef NWN_CLASS_EXTENSION_CExtendedServerInfo
    NWN_CLASS_EXTENSION_CExtendedServerInfo
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExtendedServerInfo)
#endif
