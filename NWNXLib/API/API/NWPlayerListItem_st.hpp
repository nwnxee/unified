#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "CExoLocString.hpp"
#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWPlayerListItem_st)
#endif

struct NWPlayerListItem_st
{
    CExoString sCommunityName;
    CExoLocString sLocFirstName;
    CExoLocString sLocLastName;
    BOOL bIsPrimaryPlayer;

#ifdef NWN_CLASS_EXTENSION_NWPlayerListItem_st
    NWN_CLASS_EXTENSION_NWPlayerListItem_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWPlayerListItem_st)
#endif
