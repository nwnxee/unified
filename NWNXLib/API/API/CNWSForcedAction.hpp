#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"
#include "Vector.hpp"

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSForcedAction)
#endif

struct CNWSForcedAction
{
    uint32_t m_nActionId;
    uint16_t m_nGroupId;
    OBJECT_ID m_oidArea;
    Vector m_vTargetPosition;
    OBJECT_ID m_oidTarget;

    CNWSForcedAction();
    ~CNWSForcedAction();
    BOOL SaveForcedAction(CResGFF * pRes, CResStruct * pStruct);
    BOOL LoadForcedAction(CResGFF * pRes, CResStruct * pStruct);

#ifdef NWN_CLASS_EXTENSION_CNWSForcedAction
    NWN_CLASS_EXTENSION_CNWSForcedAction
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSForcedAction)
#endif
