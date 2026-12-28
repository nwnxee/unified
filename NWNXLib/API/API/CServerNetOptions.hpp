#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CServerNetOptions)
#endif

struct CServerNetOptions
{
    int32_t m_nGameRegion;
    CExoString m_szGameDetails;
    int16_t m_GameType;
    BOOL m_bNetworkRelaysEnabled;

    CServerNetOptions() : m_nGameRegion(0), m_GameType(0), m_bNetworkRelaysEnabled(true) {}

#ifdef NWN_CLASS_EXTENSION_CServerNetOptions
    NWN_CLASS_EXTENSION_CServerNetOptions
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CServerNetOptions)
#endif
