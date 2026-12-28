#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"

struct CGameObject;
struct CGameObjectArrayNode;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CGameObjectArray)
#endif

struct CGameObjectArray
{
    CGameObjectArrayNode ** m_pArray;
    uint32_t m_nNextObjectArrayID[2];
    uint32_t m_nNextCharArrayID[2];
    uint32_t m_nLogGameObjectCache;
    uint32_t m_nGameObjectCache;
    BOOL m_bClientMode;
    uint32_t m_nArraySize;

    static const OBJECT_ID INVALIDOBJID;
    static const OBJECT_ID MINCHAROBJID;
    static const OBJECT_ID MAXCHAROBJID;
    static const OBJECT_ID MINOBJECTID;
    static const OBJECT_ID MAXOBJECTID;
    static const uint32_t CHAROBJECT_MASK;
    static const uint32_t LISTTYPE_MASK;
    static const uint32_t MIN_LOG_GAME_OBJECT_CACHE;
    static const uint32_t DEFAULT_LOG_GAME_OBJECT_CACHE;
    static const uint32_t MAX_LOG_GAME_OBJECT_CACHE;
    static const uint8_t SUCCESS;
    static const uint8_t BAD_ID;
    static const uint8_t OUT_OF_MEMORY;
    static const uint8_t INVALIDLIST;
    static const uint8_t NULL_GAMEOBJECT;
    static const uint8_t INTERNALOBJECT;
    static const uint8_t EXTERNALOBJECT;

    CGameObjectArray(BOOL clientMode = true);
    ~CGameObjectArray();
    uint8_t AddCharacterObjectAtPos(OBJECT_ID ID, CGameObject * ptr);
    uint8_t AddObjectAtPos(OBJECT_ID ID, CGameObject * ptr);
    uint8_t AddExternalObject(OBJECT_ID & ID, CGameObject * ptr, BOOL CharacterObject = false);
    uint8_t AddInternalObject(OBJECT_ID & ID, CGameObject * ptr, BOOL CharacterObject = false);
    void Clean(uint16_t nList);
    uint8_t Delete(OBJECT_ID ID);
    uint8_t Delete(OBJECT_ID ID, CGameObject ** ptr);
    uint8_t GetGameObject(OBJECT_ID ID, CGameObject ** ptr);

#ifdef NWN_CLASS_EXTENSION_CGameObjectArray
    NWN_CLASS_EXTENSION_CGameObjectArray
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CGameObjectArray)
#endif
