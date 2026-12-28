#pragma once
#include "nwn_api.hpp"

#include <cstring>

#include "CResGFF.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResARE)
#endif

struct CResARE : CResGFF
{
    CResARE()
    {
        strncpy(m_pFileType, "ARE ", 4);
    }

#ifdef NWN_CLASS_EXTENSION_CResARE
    NWN_CLASS_EXTENSION_CResARE
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResARE)
#endif
