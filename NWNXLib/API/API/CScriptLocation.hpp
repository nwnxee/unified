#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"
#include "Vector.hpp"

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptLocation)
#endif

struct CScriptLocation
{
    Vector m_vPosition;
    Vector m_vOrientation;
    OBJECT_ID m_oArea;

    CScriptLocation()
    {
        m_oArea = 0x7f000000;
    }
    void CopyScriptLocation(CScriptLocation * pLocation);
    BOOL Equals(CScriptLocation * pLocation)
    {
        return (m_vPosition == pLocation->m_vPosition && m_vOrientation == pLocation->m_vOrientation && m_oArea == pLocation->m_oArea);
    }
    BOOL SaveLocation(CResGFF * pRes, CResStruct * pStruct);
    BOOL LoadLocation(CResGFF * pRes, CResStruct * pStruct);
    BOOL IsEmpty() const
    {
        return m_oArea == 0x7f000000 &&
               m_vPosition.IsZero() &&
               m_vOrientation.IsZero();
    }
    void Clear()
    {
        m_oArea = 0x7f000000;
        m_vPosition.Clear();
        m_vOrientation.Clear();
    }

#ifdef NWN_CLASS_EXTENSION_CScriptLocation
    NWN_CLASS_EXTENSION_CScriptLocation
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptLocation)
#endif
