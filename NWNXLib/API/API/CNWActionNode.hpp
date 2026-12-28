#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "OBJECT_ID.hpp"
#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWActionNode)
#endif

struct CNWActionNode
{
    uint16_t nGroupId;
    uint16_t nActionId;
    uint16_t nSpecialAttackId;
    uint32_t nSpellId;
    Vector vTargetPos;
    OBJECT_ID oidTarget;

    CNWActionNode()
    {
        nGroupId = 0xffff;
        nActionId = 0xffff;
        nSpecialAttackId = 0xffff;
        vTargetPos = Vector();
        oidTarget = 0x7f000000;
        nSpellId = 0xffffffff;
    }
    ~CNWActionNode() {}

#ifdef NWN_CLASS_EXTENSION_CNWActionNode
    NWN_CLASS_EXTENSION_CNWActionNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWActionNode)
#endif
