#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResetOption)
#endif

struct CResetOption
{
    BOOL bOnVacant;
    BOOL bOnVictory;
    BOOL bOnFailure;
    BOOL bOnDeath;
    BOOL bOnPartyDeath;

#ifdef NWN_CLASS_EXTENSION_CResetOption
    NWN_CLASS_EXTENSION_CResetOption
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResetOption)
#endif
