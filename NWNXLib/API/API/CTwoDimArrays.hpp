#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoLinkedList.hpp"
#include "CExoString.hpp"

struct C2DA;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CTwoDimArrays)
#endif

struct CTwoDimArrays
{
    enum TwoDAIndex
    {
        TwoDA_AppearanceTable,
        TwoDA_GenderTable,
        TwoDA_SurfaceMaterialTable,
        TwoDA_AreaTransitionTable,
        TwoDA_PersistentVisualEffectTable,
        TwoDA_CreatureSpeedTable,
        TwoDA_DoorTypesTable,
        TwoDA_GenericDoorsTable,
        TwoDA_PlaceablesTable,
        TwoDA_IPRPSpells,
        TwoDA_IPRPLightTable,
        TwoDA_IPRPColor,
        TwoDA_IPRPMelee,
        TwoDA_ItemPropDefTable,
        TwoDA_ItemPropsTable,
        TwoDA_CreatureSizeTable,
        TwoDA_ArmorTable,
        TwoDA_PortraitTable,
        TwoDA_SavingThrowTypesTable,
        TwoDA_IPRPSaveElementTable,
        TwoDA_PartTable,
        TwoDA_ArmorTypesTable,
        TwoDA_TileColorTable,
        TwoDA_LightColorTable,
        TwoDA_ReplaceTextureTable,
        TwoDA_TailModelTable,
        TwoDA_WingModelTable,
        TwoDA_CloakModelTable,
        TwoDA_CursorTable,
        TwoDA_ActionsTable,
        TwoDA_AmbientMusicTable,
        TwoDA_AmbientSoundTable,
        TwoDA_FootstepSoundsTable,
        TwoDA_AppearanceSoundsTable,
        TwoDA_WeaponSoundsTable,
        TwoDA_DefaultACSoundsTable,
        TwoDA_AmmunitionTypesTable,
        TwoDA_KeymapTable,
        TwoDA_PlaceableSoundsTable,
        TwoDA_DamageLevelTable,
        TwoDA_EffectIconsTable,
        TwoDA_LoadHintsTable,
        TwoDA_SwearFilterTable,
        TwoDA_PhenoTypeTable,
        TwoDA_IPRPVisualFxTable,
        TwoDA_WeatherTypesTable,
        TwoDA_ProgFxTable,
        TwoDA_StateScriptsTable,
        TwoDA_VisualEffectTable,
        TwoDA_TrapTable,
        TwoDA_SpellSchoolTable,
        TwoDA_PoisonTable,
        TwoDA_DiseaseTable,
        TwoDA_RepAdjustmentsTable,
        TwoDA_FractionalCRTable,
        TwoDA_CategoryTable,
        TwoDA_ExcitedDurationTable,
        TwoDA_RestDurationTable,
        TwoDA_EncounterDifficultyTable,
        TwoDA_IPRPMonsterDamageTable,
        TwoDA_AssociatesAnimalCompanionTable,
        TwoDA_AssociatesFamiliarTable,
        TwoDA_IPRPDamageTable,
        TwoDA_SkillVsItemCostTable,
        TwoDA_IPRPBonusCostTable,
        TwoDA_IPRPSRCostTable,
        TwoDA_IPRPNeg5CostTable,
        TwoDA_IPRPArcSpell,
        TwoDA_EncumbranceTable,
        TwoDA_PartsBelt,
        TwoDA_PartsBicep,
        TwoDA_PartsChest,
        TwoDA_PartsFoot,
        TwoDA_PartsForearm,
        TwoDA_PartsHand,
        TwoDA_PartsLegs,
        TwoDA_PartsNeck,
        TwoDA_PartsPelvis,
        TwoDA_PartsShin,
        TwoDA_PartsShoulder,
        TwoDA_PartsRobe,
        TwoDA_ItemValue,
        TwoDA_Packages,
        TwoDA_Ruleset,
        TwoDA_DamageTypes,
        TwoDA_DamageTypeGroups,
        TwoDA_XpBase,
        TwoDA_RangesTable,
        TwoDA_PolymorphTable,
        TwoDA_OnHitTable,
        TwoDA_OnHitSpellTable,
        TwoDA_OnHitDurationTable,
        TwoDA_DamageHitVisualTable,
        TwoDA_IPRPACModTypeTable,
        TwoDA_IPRPWeightIncTable,
        TwoDA_BodyBagTable,
        TwoDA_IPRPFeatsTable,
        TWODA_COUNT
    };

    C2DA ** m_paIPRPCostTables;
    uint8_t m_nNumIPRPCostTables;
    uint8_t m_lstEpicBaseAttackBonus[60];
    uint8_t m_lstEpicFortificationSaveThrowBonus[60];
    uint8_t m_lstEpicWillSaveThrowBonus[60];
    uint8_t m_lstEpicReflexSaveThrowBonus[60];
    C2DA * m_p2DAs[97];
    CExoLinkedList<C2DA> * m_lstCached2DAs;
    uint8_t m_n2daCacheSize;
    CExoLinkedList<C2DA> * m_lstUserCached2DAs;
    uint8_t m_nUser2daCacheSize;

    BOOL LoadIPRPCostTables();
    BOOL UnLoadIPRPCostTables();
    BOOL LoadEpicSaves();
    BOOL LoadEpicAttacks();
    void Update2DACache(CExoLinkedList<C2DA> * lstCached2DAs, int32_t nMaxCacheSize, C2DA* p2DA);
    uint8_t GetEpicFortSaveBonus(uint8_t nLevel);
    uint8_t GetEpicRefSaveBonus(uint8_t nLevel);
    uint8_t GetEpicWillSaveBonus(uint8_t nLevel);
    uint8_t GetEpicAttackBonus(uint8_t nLevel);
    CTwoDimArrays();
    ~CTwoDimArrays();
    BOOL Load2DArrays();
    BOOL UnLoad2DArrays();
    C2DA * GetCached2DA(const CExoString s2DAName, BOOL bUpdateUser2daCache = false);
    void ClearCached2DAs();
    C2DA * GetIPRPCostTable(uint8_t nCostTable);
    C2DA * GetAppearanceTable()
    {
        return m_p2DAs[TwoDA_AppearanceTable];
    }
    C2DA * GetGenderTable()
    {
        return m_p2DAs[TwoDA_GenderTable];
    }
    C2DA * GetSurfaceMaterialTable()
    {
        return m_p2DAs[TwoDA_SurfaceMaterialTable];
    }
    C2DA * GetVisualEffectTable()
    {
        return m_p2DAs[TwoDA_VisualEffectTable];
    }
    C2DA * GetPersistentVisualEffectTable()
    {
        return m_p2DAs[TwoDA_PersistentVisualEffectTable];
    }
    C2DA * GetCreatureSpeedTable()
    {
        return m_p2DAs[TwoDA_CreatureSpeedTable];
    }
    C2DA * GetDoorTypesTable()
    {
        return m_p2DAs[TwoDA_DoorTypesTable];
    }
    C2DA * GetGenericDoorsTable()
    {
        return m_p2DAs[TwoDA_GenericDoorsTable];
    }
    C2DA * GetPlaceablesTable()
    {
        return m_p2DAs[TwoDA_PlaceablesTable];
    }
    C2DA * GetAreaTransitionTable()
    {
        return m_p2DAs[TwoDA_AreaTransitionTable];
    }
    C2DA * GetIPRPSpells()
    {
        return m_p2DAs[TwoDA_IPRPSpells];
    }
    C2DA * GetLightTable()
    {
        return m_p2DAs[TwoDA_IPRPLightTable];
    }
    C2DA * GetIPRPColor()
    {
        return m_p2DAs[TwoDA_IPRPColor];
    }
    C2DA * GetIPRPMelee()
    {
        return m_p2DAs[TwoDA_IPRPMelee];
    }
    C2DA * GetItemPropDefTable()
    {
        return m_p2DAs[TwoDA_ItemPropDefTable];
    }
    C2DA * GetItemPropsTable()
    {
        return m_p2DAs[TwoDA_ItemPropsTable];
    }
    C2DA * GetCreatureSizeTable()
    {
        return m_p2DAs[TwoDA_CreatureSizeTable];
    }
    C2DA * GetArmorTable()
    {
        return m_p2DAs[TwoDA_ArmorTable];
    }
    C2DA * GetEncumbranceTable()
    {
        return m_p2DAs[TwoDA_EncumbranceTable];
    }
    C2DA * GetPortraitTable()
    {
        return m_p2DAs[TwoDA_PortraitTable];
    }
    C2DA * GetPartsChest()
    {
        return m_p2DAs[TwoDA_PartsChest];
    }
    C2DA * GetSpellSchoolTable()
    {
        return m_p2DAs[TwoDA_SpellSchoolTable];
    }
    C2DA * GetTrapTable()
    {
        return m_p2DAs[TwoDA_TrapTable];
    }
    C2DA * GetLightColorTable()
    {
        return m_p2DAs[TwoDA_LightColorTable];
    }
    C2DA * GetDamageTable()
    {
        return m_p2DAs[TwoDA_IPRPDamageTable];
    }
    C2DA * GetPartsRobe()
    {
        return m_p2DAs[TwoDA_PartsRobe];
    }
    C2DA * GetItemValueTable()
    {
        return m_p2DAs[TwoDA_ItemValue];
    }
    C2DA * GetPackagesTable()
    {
        return m_p2DAs[TwoDA_Packages];
    }
    C2DA * GetRulesetTable()
    {
        return m_p2DAs[TwoDA_Ruleset];
    }
    C2DA * GetDamageTypesTable()
    {
        return m_p2DAs[TwoDA_DamageTypes];
    }
    C2DA * GetDamageTypeGroupsTable()
    {
        return m_p2DAs[TwoDA_DamageTypeGroups];
    }
    C2DA * GetSavingThrowTypesTable()
    {
        return m_p2DAs[TwoDA_SavingThrowTypesTable];
    }
    C2DA * GetIPRPSaveElementTable()
    {
        return m_p2DAs[TwoDA_IPRPSaveElementTable];
    }
    C2DA * GetPartTable()
    {
        return m_p2DAs[TwoDA_PartTable];
    }
    C2DA * GetArmorTypesTable()
    {
        return m_p2DAs[TwoDA_ArmorTypesTable];
    }
    C2DA * GetTileColorTable()
    {
        return m_p2DAs[TwoDA_TileColorTable];
    }
    C2DA * GetReplaceTextureTable()
    {
        return m_p2DAs[TwoDA_ReplaceTextureTable];
    }
    C2DA * GetTailModelTable()
    {
        return m_p2DAs[TwoDA_TailModelTable];
    }
    C2DA * GetWingModelTable()
    {
        return m_p2DAs[TwoDA_WingModelTable];
    }
    C2DA * GetCloakModelTable()
    {
        return m_p2DAs[TwoDA_CloakModelTable];
    }
    C2DA * GetCursorTable()
    {
        return m_p2DAs[TwoDA_CursorTable];
    }
    C2DA * GetActionsTable()
    {
        return m_p2DAs[TwoDA_ActionsTable];
    }
    C2DA * GetAmbientMusicTable()
    {
        return m_p2DAs[TwoDA_AmbientMusicTable];
    }
    C2DA * GetAmbientSoundTable()
    {
        return m_p2DAs[TwoDA_AmbientSoundTable];
    }
    C2DA * GetFootstepSoundsTable()
    {
        return m_p2DAs[TwoDA_FootstepSoundsTable];
    }
    C2DA * GetAppearanceSoundsTable()
    {
        return m_p2DAs[TwoDA_AppearanceSoundsTable];
    }
    C2DA * GetWeaponSoundsTable()
    {
        return m_p2DAs[TwoDA_WeaponSoundsTable];
    }
    C2DA * GetDefaultACSoundsTable()
    {
        return m_p2DAs[TwoDA_DefaultACSoundsTable];
    }
    C2DA * GetAmmunitionTypesTable()
    {
        return m_p2DAs[TwoDA_AmmunitionTypesTable];
    }
    C2DA * GetKeymapTable()
    {
        return m_p2DAs[TwoDA_KeymapTable];
    }
    C2DA * GetPlaceableSoundsTable()
    {
        return m_p2DAs[TwoDA_PlaceableSoundsTable];
    }
    C2DA * GetDamageLevelTable()
    {
        return m_p2DAs[TwoDA_DamageLevelTable];
    }
    C2DA * GetEffectIconsTable()
    {
        return m_p2DAs[TwoDA_EffectIconsTable];
    }
    C2DA * GetLoadHintsTable()
    {
        return m_p2DAs[TwoDA_LoadHintsTable];
    }
    C2DA * GetSwearFilterTable()
    {
        return m_p2DAs[TwoDA_SwearFilterTable];
    }
    C2DA * GetPhenoTypeTable()
    {
        return m_p2DAs[TwoDA_PhenoTypeTable];
    }
    C2DA * GetIPRPVisualFxTable()
    {
        return m_p2DAs[TwoDA_IPRPVisualFxTable];
    }
    C2DA * GetWeatherTypesTable()
    {
        return m_p2DAs[TwoDA_WeatherTypesTable];
    }
    C2DA * GetProgFxTable()
    {
        return m_p2DAs[TwoDA_ProgFxTable];
    }
    C2DA * GetStateScriptsTable()
    {
        return m_p2DAs[TwoDA_StateScriptsTable];
    }
    C2DA * GetPoisonTable()
    {
        return m_p2DAs[TwoDA_PoisonTable];
    }
    C2DA * GetDiseaseTable()
    {
        return m_p2DAs[TwoDA_DiseaseTable];
    }
    C2DA * GetRepAdjustmentsTable()
    {
        return m_p2DAs[TwoDA_RepAdjustmentsTable];
    }
    C2DA * GetFractionalCRTable()
    {
        return m_p2DAs[TwoDA_FractionalCRTable];
    }
    C2DA * GetEncounterDifficultyTable()
    {
        return m_p2DAs[TwoDA_EncounterDifficultyTable];
    }
    C2DA * GetCategoryTable()
    {
        return m_p2DAs[TwoDA_CategoryTable];
    }
    C2DA * GetExcitedDurationTable()
    {
        return m_p2DAs[TwoDA_ExcitedDurationTable];
    }
    C2DA * GetRestDurationTable()
    {
        return m_p2DAs[TwoDA_RestDurationTable];
    }
    C2DA * GetPartsBelt()
    {
        return m_p2DAs[TwoDA_PartsBelt];
    }
    C2DA * GetPartsBicep()
    {
        return m_p2DAs[TwoDA_PartsBicep];
    }
    C2DA * GetPartsFoot()
    {
        return m_p2DAs[TwoDA_PartsFoot];
    }
    C2DA * GetPartsForearm()
    {
        return m_p2DAs[TwoDA_PartsForearm];
    }
    C2DA * GetPartsHand()
    {
        return m_p2DAs[TwoDA_PartsHand];
    }
    C2DA * GetPartsLegs()
    {
        return m_p2DAs[TwoDA_PartsLegs];
    }
    C2DA * GetPartsNeck()
    {
        return m_p2DAs[TwoDA_PartsNeck];
    }
    C2DA * GetPartsPelvis()
    {
        return m_p2DAs[TwoDA_PartsPelvis];
    }
    C2DA * GetPartsShin()
    {
        return m_p2DAs[TwoDA_PartsShin];
    }
    C2DA * GetPartsShoulder()
    {
        return m_p2DAs[TwoDA_PartsShoulder];
    }
    C2DA * GetXpBase()
    {
        return m_p2DAs[TwoDA_XpBase];
    }
    C2DA * GetAssociatesAnimalCompanionTable()
    {
        return m_p2DAs[TwoDA_AssociatesAnimalCompanionTable];
    }
    C2DA * GetAssociatesFamiliarTable()
    {
        return m_p2DAs[TwoDA_AssociatesFamiliarTable];
    }
    C2DA * GetSkillVsItemCostTable()
    {
        return m_p2DAs[TwoDA_SkillVsItemCostTable];
    }
    C2DA * GetRangesTable()
    {
        return m_p2DAs[TwoDA_RangesTable];
    }
    C2DA * GetPolymorphTable()
    {
        return m_p2DAs[TwoDA_PolymorphTable];
    }
    C2DA * GetDamageHitVisualTable()
    {
        return m_p2DAs[TwoDA_DamageHitVisualTable];
    }
    C2DA * GetBodyBagTable()
    {
        return m_p2DAs[TwoDA_BodyBagTable];
    }
    C2DA * GetIPRPFeatsTable()
    {
        return m_p2DAs[TwoDA_IPRPFeatsTable];
    }
    C2DA * GetMonsterDamageTable()
    {
        return m_p2DAs[TwoDA_IPRPMonsterDamageTable];
    }
    C2DA * GetOnHitTable()
    {
        return m_p2DAs[TwoDA_OnHitTable];
    }
    C2DA * GetOnHitSpellTable()
    {
        return m_p2DAs[TwoDA_OnHitSpellTable];
    }
    C2DA * GetOnHitDurationTable()
    {
        return m_p2DAs[TwoDA_OnHitDurationTable];
    }
    C2DA * GetACModTypeTable()
    {
        return m_p2DAs[TwoDA_IPRPACModTypeTable];
    }
    C2DA * GetWeightIncTable()
    {
        return m_p2DAs[TwoDA_IPRPWeightIncTable];
    }
    C2DA * GetArcaneSpellFailureTable()
    {
        return m_p2DAs[TwoDA_IPRPArcSpell];
    }
    C2DA * GetItemPropBonusCostTable()
    {
        return m_p2DAs[TwoDA_IPRPBonusCostTable];
    }
    C2DA * GetItemPropSRTable()
    {
        return m_p2DAs[TwoDA_IPRPSRCostTable];
    }
    C2DA * GetItemPropNeg5CostTable()
    {
        return m_p2DAs[TwoDA_IPRPNeg5CostTable];
    }

#ifdef NWN_CLASS_EXTENSION_CTwoDimArrays
    NWN_CLASS_EXTENSION_CTwoDimArrays
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CTwoDimArrays)
#endif
