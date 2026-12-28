#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <cstring>

#include "OBJECT_ID.hpp"
#include "ObjectVisualTransformData.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSCreatureAppearanceInfo)
#endif

struct CNWSCreatureAppearanceInfo
{
    OBJECT_ID m_oidLeftHandItem;
    OBJECT_ID m_oidRightHandItem;
    uint8_t m_nRightHandItemVFX;
    uint8_t m_nLeftHandItemVFX;
    OBJECT_ID m_oidChestItem;
    OBJECT_ID m_oidHeadItem;
    uint16_t m_nAppearanceType;
    uint8_t m_nPhenoType;
    uint8_t m_nGender;
    uint8_t m_nSkinColor;
    uint8_t m_nHairColor;
    uint8_t m_nTattooColor1;
    uint8_t m_nTattooColor2;
    uint16_t m_pPartVariation[19];
    uint16_t m_nHeadVariation;
    uint32_t m_nTailVariation;
    uint32_t m_nWingVariation;
    OBJECT_ID m_oidCloakItem;
    ObjectVisualTransformData m_pRightHandItemVisualTransform;
    ObjectVisualTransformData m_pLeftHandItemVisualTransform;

    CNWSCreatureAppearanceInfo()
    {
        Clear();
    }
    void Clear()
    {
        m_oidLeftHandItem = 0x7f000000;
        m_oidRightHandItem = 0x7f000000;
        m_nRightHandItemVFX = 0;
        m_nLeftHandItemVFX = 0;
        m_oidChestItem = 0x7f000000;
        m_oidHeadItem = 0x7f000000;
        m_nAppearanceType = 0;
        m_nPhenoType = 0;
        m_nGender = 0;
        m_nSkinColor = 0;
        m_nHairColor = 0;
        m_nTattooColor1 = 0;
        m_nTattooColor2 = 0;
        memset( m_pPartVariation, 1, sizeof( uint16_t ) * 18 );
        m_pPartVariation[15] = 0;
        m_pPartVariation[14] = 0;
        m_pPartVariation[8] = 0;
        m_pPartVariation[18] = 0;
        m_nHeadVariation = 1;
        m_nTailVariation = 0;
        m_nWingVariation = 0;
        m_oidCloakItem = 0x7f000000;

        m_pRightHandItemVisualTransform.Clear();
        m_pLeftHandItemVisualTransform.Clear();
    }

#ifdef NWN_CLASS_EXTENSION_CNWSCreatureAppearanceInfo
    NWN_CLASS_EXTENSION_CNWSCreatureAppearanceInfo
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSCreatureAppearanceInfo)
#endif
