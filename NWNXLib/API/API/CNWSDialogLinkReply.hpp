#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CResRef.hpp"
#include "ScriptParam.hpp"
#include "ScriptParamsList.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSDialogLinkReply)
#endif

struct CNWSDialogLinkReply
{
    CResRef m_sActive;
    ScriptParamsList m_lConditionParams;
    uint32_t m_nIndex;
    BOOL m_bDisplayInactive;

    CNWSDialogLinkReply()
    {
        m_bDisplayInactive = false;
    }

#ifdef NWN_CLASS_EXTENSION_CNWSDialogLinkReply
    NWN_CLASS_EXTENSION_CNWSDialogLinkReply
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSDialogLinkReply)
#endif
