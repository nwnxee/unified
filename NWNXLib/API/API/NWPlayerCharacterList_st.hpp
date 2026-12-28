#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoArrayList.hpp"
#include "CExoLocString.hpp"
#include "CResRef.hpp"
#include "NWPlayerCharacterListClass_st.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWPlayerCharacterList_st)
#endif

struct NWPlayerCharacterList_st
{
    CExoLocString sLocFirstName;
    CExoLocString sLocLastName;
    uint8_t nType;
    CResRef resFileName;
    uint16_t nPortraitId;
    CResRef resPortrait;
    CExoArrayList<NWPlayerCharacterListClass_st> lstClasses;

    NWPlayerCharacterList_st()
    {
        nType = 0; nPortraitId = 0xffff;
    }

#ifdef NWN_CLASS_EXTENSION_NWPlayerCharacterList_st
    NWN_CLASS_EXTENSION_NWPlayerCharacterList_st
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWPlayerCharacterList_st)
#endif
