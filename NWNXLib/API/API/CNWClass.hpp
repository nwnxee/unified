#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"

struct CNWClass_Feat;
struct CNWRules;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWClass)
#endif

struct CNWClass
{
    struct CNWClass_Skill
    {
        uint16_t nSkill;
        BOOL bClassSkill;
    };

    uint32_t m_nName;
    uint32_t m_nShort;
    uint32_t m_nNameLower;
    uint32_t m_nNamePlural;
    uint32_t m_nDescription;
    CExoString m_sIcon;
    CExoString m_sPreReqTable;
    uint8_t m_lstBaseAttackBonus[60];
    uint8_t m_nHitDie;
    uint8_t m_nSkillPointBase;
    uint8_t m_lstFortificationSaveThrowBonus[60];
    uint8_t m_lstWillSaveThrowBonus[60];
    uint8_t m_lstReflexSaveThrowBonus[60];
    uint8_t ** m_lstSpellKnownTable;
    uint8_t m_lstSpellLevelsPerLevel[40];
    uint8_t * m_lstSpellGainTable[40];
    CNWClass_Skill * m_lstSkillTable;
    uint16_t m_nNumSkills;
    CNWClass_Feat * m_lstFeatTable;
    uint16_t m_nNumFeats;
    uint8_t m_lstBonusFeatsTable[60];
    int8_t m_lstAbilityGainTable[60][6];
    int8_t m_lstNaturalACGainTable[60];
    uint8_t m_nPrimaryAbility;
    uint8_t m_pnRecommendedAbilities[6];
    uint8_t m_nClassRestrictions;
    uint8_t m_nClassRestrictionType;
    BOOL m_nClassRestrictionsInversed;
    uint8_t m_pnEffectiveCRForLevel[41];
    BOOL m_bIsPlayerClass;
    BOOL m_bIsSpellCasterClass;
    uint8_t m_nMaxLevel;
    BOOL m_bXPPenalty;
    uint32_t m_nDefaultPackage;
    uint8_t m_nSpellcastingAbility;
    BOOL m_bNeedsToMemorizeSpells;
    BOOL m_bSpellbookRestricted;
    BOOL m_bHasDomains;
    BOOL m_bHasSpecialization;
    BOOL m_bCanLearnFromScrolls;
    BOOL m_bIsArcane;
    BOOL m_bSuffersArcaneSpellFailure;
    CExoString m_sSpellsTableColumn;
    float m_fCasterLevelMultiplier;
    int32_t m_nMinCastingLevel;
    BOOL m_bCanCastSpontaneously;
    uint8_t m_nMinAssociateLevel;
    uint8_t m_nArcSpellUsePerDayLevel;
    uint8_t m_nDivSpellUsePerDayLevel;
    uint8_t m_nEpicLevel;
    BOOL m_bSkipSpellSelection;

    static const uint8_t CCLASS_BARBARIAN;
    static const uint8_t CCLASS_BARD;
    static const uint8_t CCLASS_CLERIC;
    static const uint8_t CCLASS_DRUID;
    static const uint8_t CCLASS_FIGHTER;
    static const uint8_t CCLASS_MONK;
    static const uint8_t CCLASS_PALADIN;
    static const uint8_t CCLASS_RANGER;
    static const uint8_t CCLASS_ROGUE;
    static const uint8_t CCLASS_SORCERER;
    static const uint8_t CCLASS_WIZARD;
    static const uint8_t CCLASS_ABERRATION;
    static const uint8_t CCLASS_ANIMAL;
    static const uint8_t CCLASS_CONSTRUCT;
    static const uint8_t CCLASS_HUMANOID;
    static const uint8_t CCLASS_MONSTROUS;
    static const uint8_t CCLASS_ELEMENTAL;
    static const uint8_t CCLASS_FEY;
    static const uint8_t CCLASS_DRAGON;
    static const uint8_t CCLASS_UNDEAD;
    static const uint8_t CCLASS_COMMONER;
    static const uint8_t CCLASS_BEAST;
    static const uint8_t CCLASS_GIANT;
    static const uint8_t CCLASS_MAGICBEAST;
    static const uint8_t CCLASS_OUTSIDER;
    static const uint8_t CCLASS_SHAPECHANGER;
    static const uint8_t CCLASS_VERMIN;
    static const uint8_t CCLASS_SHADOWDANCER;
    static const uint8_t CCLASS_HARPER;
    static const uint8_t CCLASS_ARCANEARCHER;
    static const uint8_t CCLASS_ASSASSIN;
    static const uint8_t CCLASS_BLACKGUARD;
    static const uint8_t CCLASS_DIVINECHAMPION;
    static const uint8_t CCLASS_KENSEI;
    static const uint8_t CCLASS_PALEMASTER;
    static const uint8_t CCLASS_SHIFTER;
    static const uint8_t CCLASS_DWARVENDEFENDER;
    static const uint8_t CCLASS_DRAGONDISCIPLE;
    static const uint8_t CCLASS_OOZE;
    static const uint8_t CCLASS_EYE_OF_GRUUMSH;
    static const uint8_t CCLASS_SHOU_DISCIPLE;
    static const uint8_t CCLASS_MAX;

    CNWClass();
    ~CNWClass();
    CExoString GetNameText();
    CExoString GetShortNameText();
    CExoString GetNameLowerText();
    CExoString GetNamePluralText();
    CExoString GetDescriptionText();
    uint8_t GetAttackBonus(uint8_t nLevel);
    uint8_t GetBonusFeats(uint8_t nLevel);
    uint8_t GetFortSaveBonus(uint8_t nLevel);
    uint8_t GetRefSaveBonus(uint8_t nLevel);
    uint8_t GetWillSaveBonus(uint8_t nLevel);
    uint8_t GetSpellGain(uint8_t nLevel, uint8_t nSpellLevel);
    uint8_t GetSpellsKnownPerLevel(uint8_t nLevel, uint8_t nSpellLevel, uint8_t nClass, uint16_t nRace, uint8_t nCastingAbilityBase);
    void LoadAttackBonusTable(CExoString sTable);
    void LoadFeatsTable(CExoString sTable, CNWRules * pRules);
    void LoadSavingThrowTable(CExoString sTable);
    void LoadSkillsTable(CExoString sTable);
    void LoadBonusFeatsTable(CExoString sTable);
    void LoadSpellGainTable(CExoString sTable);
    void LoadSpellKnownTable(CExoString sTable);
    void LoadStatGainTable(CExoString sTable);
    BOOL IsSkillUseable(uint16_t nSkill);
    BOOL IsSkillClassSkill(uint16_t nSkill);
    BOOL GetIsAlignmentAllowed(uint8_t nGoodEvilConst, uint8_t nLawChaosConst);
    uint8_t GetLevelFeatGranted(uint16_t nFeat);
    CNWClass_Feat * GetClassFeat(uint16_t nFeat);
    BOOL IsBonusFeat(uint16_t nFeat);
    BOOL IsNormalFeat(uint16_t nFeat);
    BOOL IsGrantedFeat(uint16_t nFeat, uint8_t & nLevelGranted);
    BOOL IsFeatUseable(uint16_t nFeat);
    uint8_t GetLevelGranted(uint16_t nFeat);
    int8_t GetAbilityGainForSingleLevel(int ability, int level);
    int8_t GetAbilityGainForLevel(int ability, int level);
    int8_t GetNaturalACGainForLevel(int level);

#ifdef NWN_CLASS_EXTENSION_CNWClass
    NWN_CLASS_EXTENSION_CNWClass
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWClass)
#endif
