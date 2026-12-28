#pragma once
#include "nwn_api.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CServerOptionLookup)
#endif

struct CServerOptionLookup
{
    const char * szCategory;
    const char * szOptionName;
    int * pData;
    int nType;

    CServerOptionLookup(const char * szCategoryIn, const char * szOptionNameIn, int * pDataIn, int nTypeIn)
    {
        szCategory = szCategoryIn;
        szOptionName = szOptionNameIn;
        pData = pDataIn;
        nType = nTypeIn;
    }
    CServerOptionLookup() {}

#ifdef NWN_CLASS_EXTENSION_CServerOptionLookup
    NWN_CLASS_EXTENSION_CServerOptionLookup
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CServerOptionLookup)
#endif
