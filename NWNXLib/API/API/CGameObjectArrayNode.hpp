#pragma once
#include "nwn_api.hpp"

#include <cstdint>

struct CGameObject;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CGameObjectArrayNode)
#endif

struct CGameObjectArrayNode
{
    uint32_t m_objectId;
    CGameObject * m_objectPtr;
    CGameObjectArrayNode * m_nextNode;

    CGameObjectArrayNode()
    {
        m_objectId = 0; m_objectPtr = nullptr; m_nextNode = nullptr;
    }

#ifdef NWN_CLASS_EXTENSION_CGameObjectArrayNode
    NWN_CLASS_EXTENSION_CGameObjectArrayNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CGameObjectArrayNode)
#endif
