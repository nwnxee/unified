#pragma once
#include "nwn_api.hpp"

#include <cstring>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(TextureReplaceInfo)
#endif

struct TextureReplaceInfo
{
    char m_sOldName[17];
    char m_sNewName[17];

    TextureReplaceInfo(const char * sOld = "", const char * sNew = "")
    {
        memset(this, 0, sizeof(*this));
        strncpy(m_sOldName, sOld, 16);
        strncpy(m_sNewName, sNew, 16);
    }

#ifdef NWN_CLASS_EXTENSION_TextureReplaceInfo
    NWN_CLASS_EXTENSION_TextureReplaceInfo
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(TextureReplaceInfo)
#endif
