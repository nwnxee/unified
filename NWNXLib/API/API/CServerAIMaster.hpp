#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CExoLinkedList.hpp"
#include "CExoString.hpp"
#include "CServerAIEventNode.hpp"
#include "CServerAIList.hpp"
#include "OBJECT_ID.hpp"

struct CGameEffect;
struct CGameEffectApplierRemover;
struct CItemPropertyApplierRemover;
struct CNWItemProperty;
struct CNWSCreature;
struct CNWSItem;
struct CNWSObject;
struct CResGFF;
struct CResStruct;
struct CServerExoAppInternal;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CServerAIMaster)
#endif

struct CServerAIMaster
{
    CServerExoAppInternal * m_pExoAppInternal;
    CServerAIList m_apGameAIList[5];
    CExoLinkedList <CServerAIEventNode> m_lEventQueue;
    CGameEffectApplierRemover * m_pGameEffectApplierRemover;
    CItemPropertyApplierRemover * m_pItemPropertyApplierRemover;
    int32_t m_nScriptsRun;
    int32_t m_nScriptsRunSize;
    CExoString * m_psScriptsRun;
    BOOL m_bPlotPathRun;
    BOOL m_bGridPathRun;
    BOOL m_bUpdateVisibleListRun;
    BOOL m_bBroadcastAOORun;
    BOOL m_bTrapCheckRun;
    int32_t m_nLastActionRun;
    CExoArrayList<int32_t> * m_pAttackRepAdj;
    CExoArrayList<int32_t> * m_pTheftRepAdj;
    CExoArrayList<int32_t> * m_pKillRepAdj;
    CExoArrayList<int32_t> * m_pHelpRepAdj;

    static const uint32_t EVENT_TIMED_EVENT;
    static const uint32_t EVENT_ENTERED_TRIGGER;
    static const uint32_t EVENT_LEFT_TRIGGER;
    static const uint32_t EVENT_APPLY_EFFECT;
    static const uint32_t EVENT_REMOVE_EFFECT;
    static const uint32_t EVENT_REMOVE_FROM_AREA;
    static const uint32_t EVENT_OPEN_OBJECT;
    static const uint32_t EVENT_CLOSE_OBJECT;
    static const uint32_t EVENT_SPELL_IMPACT;
    static const uint32_t EVENT_PLAY_ANIMATION;
    static const uint32_t EVENT_SIGNAL_EVENT;
    static const uint32_t EVENT_DESTROY_OBJECT;
    static const uint32_t EVENT_UNLOCK_OBJECT;
    static const uint32_t EVENT_LOCK_OBJECT;
    static const uint32_t EVENT_ON_MELEE_ATTACKED;
    static const uint32_t EVENT_SPAWN_BODY_BAG;
    static const uint32_t EVENT_FORCED_ACTION;
    static const uint32_t EVENT_ITEM_ON_HIT_SPELL_IMPACT;
    static const uint32_t EVENT_BROADCAST_AOO;
    static const uint32_t EVENT_BROADCAST_SAFE_PROJECTILE;
    static const uint32_t EVENT_FEEDBACK_MESSAGE;
    static const uint32_t EVENT_ABILITY_EFFECT_APPLIED;
    static const uint32_t EVENT_DECREMENT_STACKSIZE;
    static const uint32_t EVENT_SUMMON_CREATURE;
    static const uint32_t EVENT_ACQUIRE_ITEM;
    static const uint32_t EVENT_WHIRLWIND_ATTACK;
    static const uint32_t EVENT_BOOT_PC;
    static const uint32_t EVENT_DESTROY_AREA;
    static const uint64_t AI_UPDATE_TIME_HI_RES;

    CServerAIMaster();
    ~CServerAIMaster();
    void SetExoAppInternal(CServerExoAppInternal * pExoAppInternal);
    void UpdateState();
    void ClearEventQueue();
    BOOL AddObject(CNWSObject * pObject, int32_t nAILevel);
    BOOL RemoveObject(CNWSObject * pObject);
    BOOL SetAILevel(CNWSObject * pObject, int32_t nAILevel);
    BOOL AddEventDeltaTime(uint32_t nDaysFromNow, uint32_t nTimeFromNow, OBJECT_ID nCallerObjectId, OBJECT_ID nObjectId, uint32_t nEventId, void * pScript = nullptr);
    BOOL AddEventAbsoluteTime(uint32_t nCalendarDay, uint32_t nTimeOfDay, OBJECT_ID nCallerObjectId, OBJECT_ID nObjectId, uint32_t nEventId, void * pScript = nullptr);
    BOOL AddEventAbsoluteTimeViaTail(uint32_t nCalendarDay, uint32_t nTimeOfDay, OBJECT_ID nCallerObjectId, OBJECT_ID nObjectId, uint32_t nEventId, void * pScript = nullptr);
    BOOL EventPending(uint32_t nCalendarDay, uint32_t nTimeOfDay);
    BOOL GetPendingEvent(uint32_t * nCalendarDay, uint32_t * nTimeOfDay, OBJECT_ID * nCallerObjectId, OBJECT_ID * nObjectId, uint32_t * nEventId, void ** pScript);
    BOOL SaveEventQueue(CResGFF * pRes, CResStruct * pStruct);
    BOOL LoadEventQueue(CResGFF * pRes, CResStruct * pStruct);
    int32_t OnEffectApplied(CNWSObject * pObject, CGameEffect * effect, BOOL bLoadingGame = false);
    int32_t OnEffectRemoved(CNWSObject * pObject, CGameEffect * effect);
    int32_t OnItemPropertyApplied(CNWSItem * pItem, CNWItemProperty * pItemProperty, CNWSCreature * pTargetCreature, uint32_t nTargetInventorySlot, BOOL bLoadingGame);
    int32_t OnItemPropertyRemoved(CNWSItem * pItem, CNWItemProperty * pItemProperty, CNWSCreature * pTargetCreature, uint32_t nTargetInventorySlot);
    void AdjustTargetAndWitnessReputations(OBJECT_ID oidTarget, OBJECT_ID oidSource, int32_t nActionType);
    void LoadReputationAdjustments();
    void ClearScriptsRun();
    CExoString * GetScriptsRun();
    void AppendToScriptsRun(CExoString sScriptName);
    void DeleteEventData(uint32_t nEventId, void * pEventData);

#ifdef NWN_CLASS_EXTENSION_CServerAIMaster
    NWN_CLASS_EXTENSION_CServerAIMaster
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CServerAIMaster)
#endif
