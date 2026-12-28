#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSPVPEntry)
#endif

struct CNWSPVPEntry
{
    OBJECT_ID m_oidPC;
    BOOL m_bILikePlayer;
    BOOL m_bPlayerLikesMe;

#ifdef NWN_CLASS_EXTENSION_CNWSPVPEntry
    NWN_CLASS_EXTENSION_CNWSPVPEntry
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSPVPEntry)
#endif
