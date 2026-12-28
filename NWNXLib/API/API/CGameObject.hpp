#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CCallbackHandlerBase.hpp"
#include "OBJECT_ID.hpp"

struct CNWCArea;
struct CNWCAreaOfEffectObject;
struct CNWCCreature;
struct CNWCDoor;
struct CNWCItem;
struct CNWCModule;
struct CNWCObject;
struct CNWCPlaceable;
struct CNWCProjectile;
struct CNWCSoundObject;
struct CNWCStore;
struct CNWCTrigger;
struct CNWSArea;
struct CNWSAreaOfEffectObject;
struct CNWSCreature;
struct CNWSDoor;
struct CNWSEncounter;
struct CNWSItem;
struct CNWSModule;
struct CNWSObject;
struct CNWSPlaceable;
struct CNWSPlayerTURD;
struct CNWSSoundObject;
struct CNWSStore;
struct CNWSTrigger;
struct CNWSWaypoint;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CGameObject)
#endif

struct CGameObject : CCallbackHandlerBase
{
    OBJECT_ID m_idSelf;
    uint8_t m_nObjectType;
    void* m_pNwnxData;

    static const uint8_t OBJECT_TYPE_GUI;
    static const uint8_t OBJECT_TYPE_TILE;
    static const uint8_t OBJECT_TYPE_MODULE;
    static const uint8_t OBJECT_TYPE_AREA;
    static const uint8_t OBJECT_TYPE_CREATURE;
    static const uint8_t OBJECT_TYPE_ITEM;
    static const uint8_t OBJECT_TYPE_TRIGGER;
    static const uint8_t OBJECT_TYPE_PROJECTILE;
    static const uint8_t OBJECT_TYPE_PLACEABLE;
    static const uint8_t OBJECT_TYPE_DOOR;
    static const uint8_t OBJECT_TYPE_AREAOFEFFECTOBJECT;
    static const uint8_t OBJECT_TYPE_WAYPOINT;
    static const uint8_t OBJECT_TYPE_ENCOUNTER;
    static const uint8_t OBJECT_TYPE_STORE;
    static const uint8_t OBJECT_TYPE_PORTAL;
    static const uint8_t OBJECT_TYPE_SOUND;

    CGameObject(uint8_t nObjectType, OBJECT_ID oidId = 0x7f000000);
    virtual ~CGameObject() {}
    virtual void SetId(OBJECT_ID oidNew);
    virtual void ResetUpdateTimes(uint32_t nCalendarDay, uint32_t nTimeOfDay);
    virtual CNWCObject * AsNWCObject();
    virtual CNWSObject * AsNWSObject();
    virtual CNWCDoor * AsNWCDoor();
    virtual CNWSDoor * AsNWSDoor();
    virtual CNWCModule * AsNWCModule();
    virtual CNWSModule * AsNWSModule();
    virtual CNWCArea * AsNWCArea();
    virtual CNWSArea * AsNWSArea();
    virtual CNWCCreature * AsNWCCreature();
    virtual CNWSCreature * AsNWSCreature();
    virtual CNWCItem * AsNWCItem();
    virtual CNWSItem * AsNWSItem();
    virtual CNWCTrigger * AsNWCTrigger();
    virtual CNWSTrigger * AsNWSTrigger();
    virtual CNWCProjectile * AsNWCProjectile();
    virtual CNWSPlayerTURD * AsNWSPlayerTURD();
    virtual CNWSPlaceable * AsNWSPlaceable();
    virtual CNWCPlaceable * AsNWCPlaceable();
    virtual CNWSAreaOfEffectObject * AsNWSAreaOfEffectObject();
    virtual CNWCAreaOfEffectObject * AsNWCAreaOfEffectObject();
    virtual CNWSWaypoint * AsNWSWaypoint();
    virtual CNWSEncounter * AsNWSEncounter();
    virtual CNWCStore * AsNWCStore();
    virtual CNWSStore * AsNWSStore();
    virtual CNWSSoundObject * AsNWSSoundObject();
    virtual CNWCSoundObject * AsNWCSoundObject();

#ifdef NWN_CLASS_EXTENSION_CGameObject
    NWN_CLASS_EXTENSION_CGameObject
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CGameObject)
#endif
