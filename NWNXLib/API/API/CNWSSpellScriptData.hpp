#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "OBJECT_ID.hpp"
#include "Vector.hpp"

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSSpellScriptData)
#endif

struct CNWSSpellScriptData
{
    int32_t m_nSpellId;
    uint16_t m_nFeatId;
    OBJECT_ID m_oidCaster;
    OBJECT_ID m_oidTarget;
    OBJECT_ID m_oidItem;
    Vector m_vTargetPosition;
    CExoString m_sScript;
    OBJECT_ID m_oidArea;
    int32_t m_nItemCastLevel;

    BOOL SaveData(CResGFF * pRes, CResStruct * pStruct);
    BOOL LoadData(CResGFF * pRes, CResStruct * pStruct);

#ifdef NWN_CLASS_EXTENSION_CNWSSpellScriptData
    NWN_CLASS_EXTENSION_CNWSSpellScriptData
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSSpellScriptData)
#endif
