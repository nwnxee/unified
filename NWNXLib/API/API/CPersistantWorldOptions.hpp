#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CPersistantWorldOptions)
#endif

struct CPersistantWorldOptions
{
    BOOL bVaultCharsOnly;
    BOOL bSaveCharsInSaveGame;
    BOOL bSuppressBaseServerVault;
    BOOL bStickyPlayerNames;
    BOOL bServerVaultByPlayerName;

    CPersistantWorldOptions() : bVaultCharsOnly(false), bSaveCharsInSaveGame(true), bSuppressBaseServerVault(false), bStickyPlayerNames(false), bServerVaultByPlayerName(false) {}

#ifdef NWN_CLASS_EXTENSION_CPersistantWorldOptions
    NWN_CLASS_EXTENSION_CPersistantWorldOptions
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CPersistantWorldOptions)
#endif
