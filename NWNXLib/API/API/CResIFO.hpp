#pragma once
#include "nwn_api.hpp"

#include <cstring>

#include "CResGFF.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CResIFO)
#endif

struct CResIFO : CResGFF
{
    CResIFO()
    {
        strncpy(m_pFileType, "IFO ", 4);
    }

#ifdef NWN_CLASS_EXTENSION_CResIFO
    NWN_CLASS_EXTENSION_CResIFO
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CResIFO)
#endif
