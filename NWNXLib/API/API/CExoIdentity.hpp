#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "STRREF.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CExoIdentity)
#endif

struct CExoIdentity
{
    enum IdentityType
    {
        INVALID = -1,
        LEGACY_ANDROID = 0,
        GOOGLE_PLAY_GAMES = 1,
        STEAM = 2,
        NINTENDO = 3,
        SONY = 4,
        MICROSOFT = 5,
        APPLE_GAME_CENTER = 6
    };

    void StartIdentityFetch();
    BOOL IsIdentityFetchComplete();
    BOOL GetIdentity(uint8_t * pIdentity, uint32_t * nIdentityLength, uint8_t * pToken, uint32_t * nTokenLength, STRREF * errorMessage);
    IdentityType GetIdentityType();

#ifdef NWN_CLASS_EXTENSION_CExoIdentity
    NWN_CLASS_EXTENSION_CExoIdentity
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CExoIdentity)
#endif
