#pragma once
#include "nwn_api.hpp"

#include "CExoString.hpp"
#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSDialogSpeaker)
#endif

struct CNWSDialogSpeaker
{
    CExoString m_sSpeaker;
    OBJECT_ID m_id;

    CNWSDialogSpeaker()
    {
        m_id = 0x7f000000;
    }

#ifdef NWN_CLASS_EXTENSION_CNWSDialogSpeaker
    NWN_CLASS_EXTENSION_CNWSDialogSpeaker
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSDialogSpeaker)
#endif
