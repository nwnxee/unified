#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "OBJECT_ID.hpp"
#include "Vector.hpp"

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CGameEffect)
#endif

struct CGameEffect
{
    uint64_t m_nID;
    uint16_t m_nType;
    uint16_t m_nSubType;
    float m_fDuration;
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;
    OBJECT_ID m_oidCreator;
    uint32_t m_nSpellId;
    BOOL m_bExpose;
    BOOL m_bShowIcon;
    int32_t m_nCasterLevel;
    CGameEffect * m_pLinkLeft;
    CGameEffect * m_pLinkRight;
    int32_t m_nNumIntegers;
    int32_t * m_nParamInteger;
    float m_nParamFloat[4];
    CExoString m_sParamString[6];
    OBJECT_ID m_oidParamObjectID[4];
    Vector m_vParamVector[2];
    BOOL m_bSkipOnLoad;
    uint64_t m_nItemPropertySourceId;
    CExoString m_sCustomTag;
    BOOL m_bIgnoreImmunity;

    static const uint16_t DURATION_TYPE_INSTANTANEOUS;
    static const uint16_t DURATION_TYPE_EQUIPPED;
    static const uint16_t DURATION_TYPE_TEMPORARY;
    static const uint16_t DURATION_TYPE_PERMANENT;
    static const uint16_t DURATION_TYPE_INNATE;
    static const uint16_t SUBTYPE_MAGICAL;
    static const uint16_t SUBTYPE_SUPERNATURAL;
    static const uint16_t SUBTYPE_EXTRAORDINARY;
    static const uint16_t SUBTYPE_UNYIELDING;
    static uint64_t m_nNextID;

    CGameEffect(BOOL bCreateNewID = true);
    CGameEffect(CGameEffect * pParent, BOOL bCopyIconVisibility = false);
    ~CGameEffect();
    CGameEffect & operator=(const CGameEffect& effect);
    uint16_t GetDurationType()
    {
        return m_nSubType & 0x07;
    }
    void SetDurationType(uint16_t nDurationType)
    {
        m_nSubType = (m_nSubType & ~0x07) | nDurationType;
    }
    uint16_t GetSubType()
    {
        return (m_nSubType & 0x38);
    }
    void SetSubType_Magical()
    {
        m_nSubType = 0x08       | (m_nSubType & ~0x38);
    }
    int32_t GetScriptEffectType(BOOL bAllTypes);
    void SetCreator(OBJECT_ID oidCreator);
    int32_t GetInteger(int32_t nStorageLocation);
    void SetInteger(int32_t nStorageLocation, int32_t nValue);
    void SetNumIntegers(int32_t nNumIntegers);
    void SetNumIntegersInitializeToNegativeOne(int32_t nNumIntegers);
    float GetFloat(int32_t nStorageLocation);
    void SetFloat(int32_t nStorageLocation, float fValue);
    OBJECT_ID GetObjectID(int32_t nStorageLocation);
    void SetObjectID(int32_t nStorageLocation, OBJECT_ID oidValue);
    const CExoString& GetString(int32_t nStorageLocation);
    void SetString(int32_t nStorageLocation, const CExoString& sString);
    Vector GetVector(int32_t nStorageLocation);
    void SetVector(int32_t nStorageLocation, Vector vVector);
    BOOL operator==(const CGameEffect & effect) const;
    BOOL operator!=(const CGameEffect & effect) const;
    void CopyEffect(CGameEffect * pEffect, BOOL bIgnoreArrayLists = false);
    void SetExpiryTime(uint32_t nCalendarDayExpiry, uint32_t nTimeOfDayExpiry);
    void GetExpiryTime(uint32_t * nCurrentCalendarDay, uint32_t * nCurrentTimeOfDay);
    const CExoString& GetCustomTag() const;
    void SetCustomTag(const CExoString& sTag);
    void SetLinked(CGameEffect * pLeft, CGameEffect * pRight);
    void UpdateLinked(BOOL bUpdateIconVisibility = false);
    void SaveGameEffect(CResGFF * pRes, CResStruct * pStruct);
    void LoadGameEffect(CResGFF * pRes, CResStruct * pStruct);

#ifdef NWN_CLASS_EXTENSION_CGameEffect
    NWN_CLASS_EXTENSION_CGameEffect
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CGameEffect)
#endif
