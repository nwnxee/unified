#pragma once
#include "nwn_api.hpp"

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "OBJECT_ID.hpp"

struct CNWSObject;
struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSTransition)
#endif

struct CNWSTransition
{
    CExoString m_sTransitionTarget;
    OBJECT_ID m_oidCachedTransitionTarget;

    CNWSTransition() : m_sTransitionTarget(""), m_oidCachedTransitionTarget(0x7f000000) {}
    CNWSObject* LookupTarget();
    void SetTarget(CNWSObject* const target);
    void SetTarget(const CExoString & target);
    void Unlink(BOOL unlinkBothEnds = false);
    void LoadFromGff(CResGFF * pRes, CResStruct * pStruct);
    void SaveToGff(CResGFF * pRes, CResStruct * pStruct);

#ifdef NWN_CLASS_EXTENSION_CNWSTransition
    NWN_CLASS_EXTENSION_CNWSTransition
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSTransition)
#endif
