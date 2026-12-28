#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"
#include "OBJECT_ID.hpp"

struct CGameObject;
struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSUUID)
#endif

struct CNWSUUID
{
    CGameObject* m_parent;
    CExoString m_uuid;

    CNWSUUID(const CNWSUUID&) = delete;
    CNWSUUID(CNWSUUID&&) = delete;
    CNWSUUID& operator=(const CNWSUUID&) = delete;
    CNWSUUID& operator=(CNWSUUID&&) = delete;
    static void* GetMapPtr();
    CNWSUUID(CGameObject*);
    virtual ~CNWSUUID();
    static bool CanCarryUUID(int32_t objectType);
    bool CanCarryUUID();
    static CExoString MakeRandom();
    static OBJECT_ID LookupObjectIdByUUID(const CExoString& uuid);
    bool TryAssign(const CExoString& uuid);
    void AssignRandom();
    CExoString GetOrAssignRandom();
    bool LoadFromGff(CResGFF* pRes, CResStruct* pStruct);
    void SaveToGff(CResGFF* pRes, CResStruct* pStruct);

#ifdef NWN_CLASS_EXTENSION_CNWSUUID
    NWN_CLASS_EXTENSION_CNWSUUID
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSUUID)
#endif
