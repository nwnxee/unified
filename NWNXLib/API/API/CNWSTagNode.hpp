#pragma once
#include "nwn_api.hpp"

#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSTagNode)
#endif

struct CNWSTagNode
{
    char m_szTag[65];
    OBJECT_ID m_oidObjectId;

#ifdef NWN_CLASS_EXTENSION_CNWSTagNode
    NWN_CLASS_EXTENSION_CNWSTagNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSTagNode)
#endif
