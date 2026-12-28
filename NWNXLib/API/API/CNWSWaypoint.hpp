#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLocString.hpp"
#include "CNWSObject.hpp"
#include "CResRef.hpp"
#include "OBJECT_ID.hpp"

struct CExoString;
struct CNWSArea;
struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSWaypoint)
#endif

struct CNWSWaypoint : CNWSObject
{
    BOOL m_bMapNote;
    BOOL m_bMapNoteEnabled;
    CExoLocString m_szMapNote;
    CExoLocString m_sLocalizedName;

    CNWSWaypoint(OBJECT_ID oidId = 0x7f000000);
    virtual ~CNWSWaypoint();
    void AddToArea(CNWSArea * pArea, float fX, float fY, float fZ, BOOL bRunScripts = true);
    virtual void AIUpdate();
    virtual CNWSWaypoint * AsNWSWaypoint();
    virtual void EventHandler(uint32_t nEventId, OBJECT_ID nCallerObjectId, void * pScript, uint32_t nCalendarDay, uint32_t nTimeOfDay);
    void RemoveFromArea();
    BOOL LoadFromTemplate(CResRef cResRef, CExoString * pTag = nullptr);
    BOOL LoadWaypoint(CResGFF * pRes, CResStruct * cWaypointStruct, CExoString * pTag = nullptr);
    BOOL SaveWaypoint(CResGFF * pRes, CResStruct * cWaypointStruct);
    virtual CExoLocString & GetFirstName();

#ifdef NWN_CLASS_EXTENSION_CNWSWaypoint
    NWN_CLASS_EXTENSION_CNWSWaypoint
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSWaypoint)
#endif
