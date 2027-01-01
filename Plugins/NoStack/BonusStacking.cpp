#include "nwnx.hpp"

#include "API/CAppManager.hpp"
#include "API/CCombatInformation.hpp"
#include "API/CCombatInformationNode.hpp"
#include "API/CNWSAreaOfEffectObject.hpp"
#include "API/CNWSCombatRound.hpp"
#include "API/CNWSCreature.hpp"
#include "API/CNWSCreatureStats.hpp"
#include "API/CNWSItem.hpp"
#include "API/CNWSObject.hpp"
#include "API/CNWSpellArray.hpp"
#include "API/CNWSRules.hpp"
#include "API/CExoArrayList.hpp"
#include "API/CServerExoApp.hpp"
#include "API/C2DA.hpp"
#include "API/CNWBaseItem.hpp"
#include "API/CNWBaseItemArray.hpp"
#include "API/CNWItemProperty.hpp"
#include "API/CNWSCombatAttackData.hpp"
#include "API/CNWSInventory.hpp"
#include "API/CTwoDimArrays.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <numeric>

namespace NostackMode
{
typedef enum
{
    Disabled,
    NoStacking,
    AllowOneSpell,
    AllowAllSpells,
    CustomTypes
} TYPE;
}

namespace NostackType
{
typedef enum
{
    Enhancement,
    Circumstance,
    Competence,
    Insight,
    Luck,
    Morale,
    Profane,
    Resistance,
    Sacred,
    Max = 20,
} TYPE;
}

using namespace NWNXLib;
using namespace NWNXLib::API;

static int s_nAbilityStackingMode = NostackMode::Disabled;
static int s_nSkillStackingMode = NostackMode::Disabled;
static int s_nSavingThrowStackingMode = NostackMode::Disabled;
static int s_nAttackBonusStackingMode = NostackMode::Disabled;
static int s_nDamageStackingMode = 0;
static bool s_bAlwaysStackPenalties = false;
static bool s_bSeparateInvalidOidEffects = false;
static bool s_bIgnoreSupernaturalInnate = false;
static std::vector<int32_t> s_nSpellBonusTypes;
static int32_t s_nSpellDefaultType = NostackType::Circumstance;
static int32_t s_nItemDefaultType = NostackType::Enhancement;

static Hooks::Hook s_GetTotalEffectBonusHook = nullptr;
static Hooks::Hook s_GetFilteredEffectListHook = nullptr;

struct EffectData
{
    OBJECT_ID objectId = Constants::OBJECT_INVALID;
    uint32_t spellId = ~0;
    int32_t strength = 0;
    uint32_t subType = 0;
};

constexpr auto MAX_DAMAGE_FLAGS = 13;

static std::vector<EffectData> s_positiveEffects;
static std::vector<EffectData> s_negativeEffects;
static int32_t s_nMaxValues[NostackType::Max + 1];

static CExoArrayList<CGameEffect*>* CNWSCreature__GetFilteredEffectList(CExoArrayList<CGameEffect*>*, CNWSCreature*, uint8_t);
int32_t CNWSCreature__GetTotalEffectBonus(CNWSCreature*, uint8_t, CNWSObject*, BOOL, BOOL, uint8_t, uint8_t, uint8_t, uint8_t, BOOL);
static int32_t GetTotalDamageBonus(CNWSCreature*, CNWSObject*, BOOL, BOOL, BOOL);


void BonusStacking() __attribute__((constructor));
void BonusStacking()
{
    s_nAbilityStackingMode = std::clamp(Config::Get<int>("ABILITY", 0), 0, static_cast<int>(NostackMode::CustomTypes));
    s_nSkillStackingMode = std::clamp(Config::Get<int>("SKILL", 0), 0, static_cast<int>(NostackMode::CustomTypes));
    s_nSavingThrowStackingMode = std::clamp(Config::Get<int>("SAVINGTHROW", 0), 0, static_cast<int>(NostackMode::CustomTypes));
    s_nAttackBonusStackingMode = std::clamp(Config::Get<int>("ATTACKBONUS", 0), 0, static_cast<int>(NostackMode::CustomTypes));
    s_nDamageStackingMode = std::clamp(Config::Get<int>("DAMAGE", 0), 0, 1);

    if (s_nDamageStackingMode)
    {
        LOG_INFO("Weapon damage stacking mode: %d", s_nDamageStackingMode);
        s_GetFilteredEffectListHook = Hooks::HookFunction(&CNWSCreature::GetFilteredEffectList, &CNWSCreature__GetFilteredEffectList, Hooks::Order::Final);
    }

    if (s_nAbilityStackingMode || s_nSkillStackingMode || s_nSavingThrowStackingMode || s_nAttackBonusStackingMode || s_nDamageStackingMode)
    {
        LOG_INFO("Property effect stacking modes -- Ability scores: %d | Skill bonuses: %d | Saving throw bonuses: %d"
            " | Attack bonuses: %d", s_nAbilityStackingMode, s_nSkillStackingMode, s_nSavingThrowStackingMode, s_nAttackBonusStackingMode);

        s_nSpellDefaultType = std::clamp(Config::Get<int>("SPELL_DEFAULT_TYPE", NostackType::Circumstance), 0, static_cast<int32_t>(NostackType::Max));
        s_nItemDefaultType = std::clamp(Config::Get<int>("ITEM_DEFAULT_TYPE", NostackType::Enhancement), 0, static_cast<int32_t>(NostackType::Max));
        s_bAlwaysStackPenalties = Config::Get<bool>("ALWAYS_STACK_PENALTIES", false);
        s_bSeparateInvalidOidEffects = Config::Get<bool>("SEPARATE_INVALID_OID_EFFECTS", false);
        s_bIgnoreSupernaturalInnate = Config::Get<bool>("IGNORE_SUPERNATURAL_INNATE", false);

        s_GetTotalEffectBonusHook = Hooks::HookFunction(&CNWSCreature::GetTotalEffectBonus, &CNWSCreature__GetTotalEffectBonus, Hooks::Order::Final);

        s_positiveEffects.reserve(50);
        s_negativeEffects.reserve(50);
    }
}

inline bool CheckRaceAlignment(uint16_t nRace, uint16_t nEffectRace, uint8_t nAlignLaw,
                               uint8_t nEffectAlignLaw, uint8_t nAlignGood, uint8_t nEffectAlignGood);
inline int32_t GetUnstackedBonus(bool negative = false, int mode = 0, bool bSupernaturalInnate = false);

inline bool IsSupernaturalAndInnate(uint32_t subType)
{
    constexpr uint32_t SupernaturalInnateMask = Constants::EffectSubType::Supernatural | Constants::EffectDurationType::Innate;
    return (subType & SupernaturalInnateMask) == SupernaturalInnateMask;
}

void AddEffect(EffectData&& effectData, bool negative)
{
    if (s_bIgnoreSupernaturalInnate && IsSupernaturalAndInnate(effectData.subType))
    {
        auto &effectList = negative ? s_negativeEffects : s_positiveEffects;
        effectList.emplace_back(effectData);
        return;
    }

    auto& effectList = negative ? s_negativeEffects : s_positiveEffects;
    if(effectData.spellId == ~0u)
    {
        if (effectData.objectId == Constants::OBJECT_INVALID && s_bSeparateInvalidOidEffects)
        {
            effectList.emplace_back(EffectData{ effectData.objectId, ~0u, effectData.strength });
        }
        else
        {
            auto effect = std::find_if(effectList.begin(), effectList.end(), [&](EffectData& data) { return data.objectId == effectData.objectId; });
            if (effect != effectList.end())
                effect->strength = std::max(effectData.strength, effect->strength);
            else
                effectList.emplace_back(EffectData{ effectData.objectId, ~0u, effectData.strength });
        }
    }
    else
    {
        auto effect = std::find_if(effectList.begin(), effectList.end(), [&](EffectData& data) { return data.spellId == effectData.spellId; });
        if (effect != effectList.end())
            effect->strength = std::max(effectData.strength, effect->strength);
        else
            effectList.emplace_back(EffectData{ ~0u, effectData.spellId, effectData.strength });
    }
}

int32_t CNWSCreature__GetTotalEffectBonus(CNWSCreature* thisPtr, uint8_t nEffectBonusType, CNWSObject* pObject, BOOL bElementalDamage,
    BOOL bForceMax, uint8_t nSaveType, uint8_t nSpecificType, uint8_t nSkill, uint8_t nAbilityScore, BOOL bOffHand)
{
    if (nEffectBonusType == Constants::EffectBonusType::Damage && s_nDamageStackingMode)
        return GetTotalDamageBonus(thisPtr, pObject, bElementalDamage, bForceMax, bOffHand);

    if (nEffectBonusType == Constants::EffectBonusType::Damage
        || ((nEffectBonusType == Constants::EffectBonusType::Attack || nEffectBonusType == Constants::EffectBonusType::TouchAttack) && !s_nAttackBonusStackingMode)
        || (nEffectBonusType == Constants::EffectBonusType::SavingThrow && !s_nSavingThrowStackingMode)
        || (nEffectBonusType == Constants::EffectBonusType::Ability && !s_nAbilityStackingMode)
        || (nEffectBonusType == Constants::EffectBonusType::Skill && !s_nSkillStackingMode)
        )
    {
        return s_GetTotalEffectBonusHook->CallOriginal<int32_t>(thisPtr, nEffectBonusType, pObject,
            bElementalDamage, bForceMax, nSaveType, nSpecificType, nSkill, nAbilityScore, bOffHand);
    }

    auto* pCurrentAttack = thisPtr->m_pcCombatRound->GetAttack(thisPtr->m_pcCombatRound->m_nCurrentAttack);
    auto nAttackType = pCurrentAttack->m_nWeaponAttackType;
    if (!nAttackType)
    {
        nAttackType = bOffHand ? 2 : 1;
    }

    uint16_t nRace = static_cast<uint16_t>(~0u);
    uint8_t nAlignLaw = static_cast<uint8_t>(~0u), nAlignGood = static_cast<uint8_t>(~0u);
    uint32_t nEffectBonus = 0, nEffectPenalty = 0, nSupernaturalInnateBonus = 0, nSupernaturalInnatePenalty = 0;

    if (pObject)
    {
        auto* pCreature = Utils::AsNWSCreature(pObject);
        if (!pCreature)
            if (auto* pAoE = Utils::AsNWSAreaOfEffectObject(pObject))
                pCreature = Globals::AppManager()->m_pServerExoApp->GetCreatureByGameObjectID(pAoE->m_oidCreator);

        if (pCreature && pCreature->m_pStats)
        {
            nRace = pCreature->m_pStats->m_nRace;
            nAlignLaw = pCreature->m_pStats->GetSimpleAlignmentLawChaos();
            nAlignGood = pCreature->m_pStats->GetSimpleAlignmentGoodEvil();
        }
    }

    s_positiveEffects.resize(0);
    s_negativeEffects.resize(0);

    switch (nEffectBonusType)
    {
        default:
            return 0;
        case Constants::EffectBonusType::Attack:
        case Constants::EffectBonusType::TouchAttack:
            for (auto i = thisPtr->m_pStats->m_nAttackBonusPtr; i < thisPtr->m_appliedEffects.num; i++)
            {
                auto nType = thisPtr->m_appliedEffects.element[i]->m_nType;
                if (nType < Constants::EffectTrueType::AttackIncrease || nType > Constants::EffectTrueType::AttackDecrease)
                    break;

                auto pEffect = thisPtr->m_appliedEffects.element[i];
                auto nEffectWeaponType = pEffect->GetInteger(1);
                bool bValidWeapon = nEffectWeaponType == 0 || nEffectWeaponType == nAttackType;
                if (nAttackType == Constants::WeaponAttackType::AdditionalWeapon)
                    bValidWeapon |= nEffectWeaponType == Constants::WeaponAttackType::MainhandWeapon
                                 || nEffectWeaponType == Constants::WeaponAttackType::CreatureLeftWeapon;
                else if (nAttackType == Constants::WeaponAttackType::AdditionalUnarmed)
                    bValidWeapon |= nEffectWeaponType == Constants::WeaponAttackType::Unarmed;

                if (bValidWeapon
                    && CheckRaceAlignment(nRace, pEffect->GetInteger(2),
                                          nAlignLaw, pEffect->GetInteger(3),
                                          nAlignGood, pEffect->GetInteger(4))
                    )
                {
                    int32_t nEffectStrength = pEffect->GetInteger(0);

                    if (nEffectWeaponType == 0 || nEffectBonusType != Constants::EffectBonusType::TouchAttack)
                    {
                        if (pEffect->m_nType == Constants::EffectTrueType::AttackIncrease)
                            AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, false);
                        else if (pEffect->m_nType == Constants::EffectTrueType::AttackDecrease)
                            AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, true);
                    }
                }
            }

            {
                nEffectBonus = GetUnstackedBonus(false, s_nAttackBonusStackingMode);
                nEffectPenalty = GetUnstackedBonus(true, s_bAlwaysStackPenalties ? NostackMode::Disabled : s_nAttackBonusStackingMode);

                if (s_bIgnoreSupernaturalInnate)
                {
                    nSupernaturalInnateBonus = GetUnstackedBonus(false, 0, true);
                    nSupernaturalInnatePenalty = GetUnstackedBonus(true, 0, true);
                }

                uint32_t nAttackBonusLimit = Globals::AppManager()->m_pServerExoApp->GetAttackBonusLimit() + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
                nEffectBonus = std::min(nEffectBonus, nAttackBonusLimit);
                nEffectPenalty = std::min(nEffectPenalty, nAttackBonusLimit);
            }
            return nEffectBonus - nEffectPenalty + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;

        case Constants::EffectBonusType::SavingThrow:
            for (int i = thisPtr->m_pStats->m_nSavingThrowBonusPtr; i < thisPtr->m_appliedEffects.num; i++)
            {
                auto nType = thisPtr->m_appliedEffects.element[i]->m_nType;
                if (nType < Constants::EffectTrueType::SavingThrowIncrease || nType > Constants::EffectTrueType::SavingThrowDecrease)
                    break;

                auto pEffect = thisPtr->m_appliedEffects.element[i];
                auto nEffectSaveType = pEffect->GetInteger(1);
                auto nEffectSpecificType = pEffect->GetInteger(2);

                if ((nEffectSaveType == 0 || nEffectSaveType == nSaveType)
                    && (nEffectSpecificType == 0 || nEffectSpecificType == nSpecificType)
                    && CheckRaceAlignment(nRace, pEffect->GetInteger(3),
                                          nAlignLaw, pEffect->GetInteger(4),
                                          nAlignGood, pEffect->GetInteger(5))
                    )
                {
                    int32_t nEffectStrength = pEffect->GetInteger(0);

                    if (pEffect->m_nType == Constants::EffectTrueType::SavingThrowIncrease)
                    {
                        AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, false);
                    }
                    else if (pEffect->m_nType == Constants::EffectTrueType::SavingThrowDecrease)
                    {
                        AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, true);
                    }
                }
            }

            nEffectBonus = GetUnstackedBonus(false, s_nSavingThrowStackingMode);
            nEffectPenalty = GetUnstackedBonus(true, s_bAlwaysStackPenalties ? NostackMode::Disabled : s_nSavingThrowStackingMode);

            if (s_bIgnoreSupernaturalInnate)
            {
                nSupernaturalInnateBonus = GetUnstackedBonus(false, 0, true);
                nSupernaturalInnatePenalty = GetUnstackedBonus(true, 0, true);
            }

            {
                uint32_t nSavingThrowBonusLimit = Globals::AppManager()->m_pServerExoApp->GetSavingThrowBonusLimit() + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
                nEffectBonus = std::min(nEffectBonus, nSavingThrowBonusLimit);
                nEffectPenalty = std::min(nEffectPenalty, nSavingThrowBonusLimit);
            }

            if (thisPtr->m_pStats->HasFeat(Constants::Feat::SacredDefense1))
            {
                int nChampionLevel = thisPtr->m_pStats->GetNumLevelsOfClass(Constants::ClassType::DivineChampion);
                if (nChampionLevel > 1)
                    nEffectBonus += nChampionLevel / 2;
            }

            return nEffectBonus - nEffectPenalty + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;

        case Constants::EffectBonusType::Ability:
            for (int i = thisPtr->m_pStats->m_nAbilityPtr; i < thisPtr->m_appliedEffects.num; i++)
            {
                auto nType = thisPtr->m_appliedEffects.element[i]->m_nType;
                if (nType < Constants::EffectTrueType::AbilityIncrease || nType > Constants::EffectTrueType::AbilityDecrease)
                    break;

                auto pEffect = thisPtr->m_appliedEffects.element[i];
                uint8_t nEffectAbility = pEffect->GetInteger(0);

                if (nEffectAbility != nAbilityScore)
                    continue;

                int32_t nEffectStrength = pEffect->GetInteger(1);

                if (pEffect->m_nType == Constants::EffectTrueType::AbilityIncrease)
                {
                    AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, false);
                }
                else if (pEffect->m_nType == Constants::EffectTrueType::AbilityDecrease)
                {
                    AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, true);
                }
            }

            nEffectBonus = GetUnstackedBonus(false, s_nAbilityStackingMode);
            nEffectPenalty = GetUnstackedBonus(true, s_bAlwaysStackPenalties ? NostackMode::Disabled : s_nAbilityStackingMode);

            if (s_bIgnoreSupernaturalInnate)
            {
                nSupernaturalInnateBonus = GetUnstackedBonus(false, 0, true);
                nSupernaturalInnatePenalty = GetUnstackedBonus(true, 0, true);
            }

            {
                uint32_t nAbilityBonusLimit = Globals::AppManager()->m_pServerExoApp->GetAbilityBonusLimit() + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
                uint32_t nAbilityPenaltyLimit = Globals::AppManager()->m_pServerExoApp->GetAbilityPenaltyLimit() + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
                nEffectBonus = std::min(nEffectBonus, nAbilityBonusLimit);
                nEffectPenalty = std::min(nEffectPenalty, nAbilityPenaltyLimit);
            }
            return nEffectBonus - nEffectPenalty + nSupernaturalInnateBonus- nSupernaturalInnatePenalty;

        case Constants::EffectBonusType::Skill:
            for (int i = thisPtr->m_pStats->m_nSkillBonusPtr; i < thisPtr->m_appliedEffects.num; i++)
            {
                auto nType = thisPtr->m_appliedEffects.element[i]->m_nType;
                if (nType < Constants::EffectTrueType::SkillIncrease || nType > Constants::EffectTrueType::SkillDecrease)
                    break;

                auto pEffect = thisPtr->m_appliedEffects.element[i];
                uint8_t nEffectSkill = pEffect->GetInteger(0);

                if ((nEffectSkill == nSkill || nEffectSkill == static_cast<uint8_t>(~0u))
                    && CheckRaceAlignment(nRace, pEffect->GetInteger(2),
                                          nAlignLaw, pEffect->GetInteger(3),
                                          nAlignGood, pEffect->GetInteger(4))
                    )
                {
                    auto nEffectStrength = pEffect->GetInteger(1);

                    if (pEffect->m_nType == Constants::EffectTrueType::SkillIncrease)
                    {
                        AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, false);
                    }
                    else if (pEffect->m_nType == Constants::EffectTrueType::SkillDecrease)
                    {
                        AddEffect(EffectData{ pEffect->m_oidCreator, pEffect->m_nSpellId, nEffectStrength, pEffect->m_nSubType }, true);
                    }
                }
            }

            nEffectBonus =  GetUnstackedBonus(false, s_nSkillStackingMode);
            nEffectPenalty = GetUnstackedBonus(true, s_bAlwaysStackPenalties ? NostackMode::Disabled : s_nSkillStackingMode);

            if (s_bIgnoreSupernaturalInnate)
            {
                nSupernaturalInnateBonus = GetUnstackedBonus(false, 0, true);
                nSupernaturalInnatePenalty = GetUnstackedBonus(true, 0, true);
            }

            {
                uint32_t nSkillBonusLimit = Globals::AppManager()->m_pServerExoApp->GetSkillBonusLimit() + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
                nEffectBonus = std::min(nEffectBonus, nSkillBonusLimit);
                nEffectPenalty = std::min(nEffectPenalty, nSkillBonusLimit);
            }

            return nEffectBonus - nEffectPenalty + nSupernaturalInnateBonus - nSupernaturalInnatePenalty;
    }

    return 0;
}


inline bool CheckRaceAlignment(uint16_t nRace, uint16_t nEffectRace, uint8_t nAlignLaw,
    uint8_t nEffectAlignLaw, uint8_t nAlignGood, uint8_t nEffectAlignGood)
{
    return (nEffectRace == nRace || nEffectRace == Constants::RacialType::All)
        && (nEffectAlignLaw == 0 || nEffectAlignLaw == nAlignLaw)
        && (nEffectAlignGood == 0 || nEffectAlignGood == nAlignGood);
}

inline int32_t GetUnstackedBonus(bool negative, int mode, bool bSupernaturalInnate)
{
    auto &effects = negative ? s_negativeEffects : s_positiveEffects;
    std::vector<EffectData> filteredEffects;

    if (s_bIgnoreSupernaturalInnate)
    {
        std::copy_if(effects.cbegin(), effects.cend(), std::back_inserter(filteredEffects), [bSupernaturalInnate](const EffectData &data)
                     { return bSupernaturalInnate ? IsSupernaturalAndInnate(data.subType) : !IsSupernaturalAndInnate(data.subType); });
        if (bSupernaturalInnate)
        {
            return std::accumulate(filteredEffects.cbegin(), filteredEffects.cend(), 0, [](uint32_t acc, const EffectData &data)
                                   { return acc + data.strength; });
        }
    }
    else
    {
        filteredEffects = effects;
    }

    auto begin = filteredEffects.cbegin();
    auto end = filteredEffects.cend();

    int32_t itemBonus = 0, spellBonus = 0;

    switch (mode)
    {
        default:
        case NostackMode::Disabled:
        {
            return std::accumulate(begin, end, 0, [](uint32_t acc, const EffectData& data) { return acc + data.strength; });
        }
        case NostackMode::NoStacking: //No stacking at all
        {
            int32_t bonus = 0;
            std::for_each(begin, end, [&](const EffectData& data) { bonus = std::max(bonus, data.strength); });
            return bonus;
        }
        case NostackMode::AllowOneSpell: //Allow highest spell bonus to stack with highest item bonus
        {
            std::for_each(begin, end, [&](const EffectData& data)
            {
                if (data.spellId != ~0u)
                    spellBonus = std::max(data.strength, spellBonus);
                else
                    itemBonus = std::max(data.strength, itemBonus);
            });

            return itemBonus + spellBonus;
        }
        case NostackMode::AllowAllSpells: //Allow all spell bonuses to stack with highest item bonus
        {
            std::for_each(begin, end, [&](const EffectData& data)
            {
                if (data.spellId != ~0u)
                    spellBonus += data.strength;
                else
                    itemBonus = std::max(data.strength, itemBonus);
            });

            return itemBonus + spellBonus;
        }
        case NostackMode::CustomTypes: //Use per-spell defined types
        {
            std::fill_n(s_nMaxValues, NostackType::Max + 1, 0);
            std::for_each(begin, end, [&](const EffectData& data)
            {
                int nBonusType = s_nItemDefaultType;
                if (data.spellId != ~0u)
                    nBonusType = data.spellId >= s_nSpellBonusTypes.size() ? s_nSpellDefaultType : s_nSpellBonusTypes[data.spellId];
                if (nBonusType == NostackType::Circumstance)
                    s_nMaxValues[nBonusType] += data.strength;
                else
                    s_nMaxValues[nBonusType] = std::max(s_nMaxValues[nBonusType], data.strength);
            });

            return std::accumulate(s_nMaxValues, s_nMaxValues + NostackType::Max + 1, 0);
        }
    }

    return 0;
}

NWNX_EXPORT ArgumentStack SetSpellBonusType(ArgumentStack&& args)
{
    if (!s_nSpellBonusTypes.size())
        s_nSpellBonusTypes.resize(Globals::Rules()->m_pSpellArray->m_nNumSpells, s_nSpellDefaultType);

    const auto nSpellId = args.extract<int32_t>();
      ASSERT_OR_THROW(nSpellId >= 0);
      ASSERT_OR_THROW(nSpellId < Globals::Rules()->m_pSpellArray->m_nNumSpells);
    const auto nBonusType = args.extract<int32_t>();
      ASSERT_OR_THROW(nBonusType >= 0);
      ASSERT_OR_THROW(nBonusType <= NostackType::Max);

    s_nSpellBonusTypes[nSpellId] = nBonusType;

    return {};
}

// The item property an item-property effect came from, so enhancements can be told apart from damage bonuses.
static bool IsEnhancementEffect(CGameEffect *pEffect)
{
    auto *pItem = Globals::AppManager()->m_pServerExoApp->GetItemByGameObjectID(pEffect->m_oidCreator);
    if (!pItem)
        return false;

    for (int32_t i = 0; i < pItem->m_lstPassiveProperties.num; i++)
    {
        const auto &ip = pItem->m_lstPassiveProperties.element[i];
        if (ip.m_nID == pEffect->m_nItemPropertySourceId)
            return ip.m_nPropertyName >= Constants::ItemProperty::EnhancementBonus
                && ip.m_nPropertyName <= Constants::ItemProperty::EnhancementBonusVSSpecificAlignment;
    }
    return false;
}

// The character sheet's damage list (CNWSCreatureStats::UpdateCombatInformation) comes from this list; the engine merges
// equal damage effects keeping the highest Rank, so weapon damage bonuses are listed as combat adds them instead.
// The list is returned by hidden pointer and the engine frees it with free(), so it is built here with realloc.
static CExoArrayList<CGameEffect*>* CNWSCreature__GetFilteredEffectList(CExoArrayList<CGameEffect*> *pList, CNWSCreature *pCreature, uint8_t nListType)
{
    if (nListType != 2)
        return s_GetFilteredEffectListHook->CallOriginal<CExoArrayList<CGameEffect*>*>(pList, pCreature, nListType);

    pList->element = nullptr;
    pList->num = pList->array_size = 0;

    static const CExoString sRank = "Rank";
    auto *pDamageTable = Globals::Rules()->m_p2DArrays->GetDamageTable();
    auto GetRank = [&](CGameEffect *pEffect)
    {
        int32_t nRank = 0;
        pDamageTable->GetINTEntry(pEffect->GetInteger(0), sRank, &nRank);
        return nRank;
    };

    // Entries that later effects may merge into; weapon damage bonuses that are not enhancements never merge.
    static std::vector<bool> s_mergeable;
    s_mergeable.clear();

    for (int32_t i = pCreature->m_pStats->m_nDamageBonusPtr; i < pCreature->m_appliedEffects.num; i++)
    {
        auto *pEffect = pCreature->m_appliedEffects.element[i];
        if (pEffect->m_nType > Constants::EffectTrueType::DamageDecrease)
            break;
        if (pEffect->m_nType != Constants::EffectTrueType::DamageIncrease && pEffect->m_nType != Constants::EffectTrueType::DamageDecrease)
            continue;

        const bool bMergeable = pEffect->m_nType == Constants::EffectTrueType::DamageDecrease || !pEffect->GetInteger(5)
            || IsEnhancementEffect(pEffect);

        bool bMerged = false;
        for (int32_t j = 0; bMergeable && j < pList->num; j++)
        {
            auto *pOther = pList->element[j];
            if (!s_mergeable[j] || pOther->m_nType != pEffect->m_nType)
                continue;

            bool bEqual = true;
            for (int32_t n = 1; bEqual && n <= 5; n++)
                bEqual = pOther->GetInteger(n) == pEffect->GetInteger(n);
            if (!bEqual || (pOther->m_nSpellId != ~0u && pEffect->m_nSpellId != ~0u && pOther->m_nSpellId != pEffect->m_nSpellId))
                continue;
            // Combat adds every misc-slot effect without a spell id (GetTotalDamageBonus AddMisc), so the sheet lists each.
            if (pEffect->GetInteger(5) == 0 && (pEffect->m_nSpellId == ~0u || pOther->m_nSpellId != pEffect->m_nSpellId))
                continue;

            if (pDamageTable && GetRank(pEffect) > GetRank(pOther))
                pList->element[j] = pEffect;
            bMerged = true;
            break;
        }
        if (bMerged)
            continue;

        if (pList->num == pList->array_size)
        {
            const int32_t nSize = pList->array_size ? pList->array_size * 2 : 16;
            auto **pGrown = static_cast<CGameEffect**>(realloc(pList->element, nSize * sizeof(CGameEffect*)));
            if (!pGrown)
                break; // out of memory: list what fits
            pList->element = pGrown;
            pList->array_size = nSize;
        }
        pList->element[pList->num++] = pEffect;
        s_mergeable.push_back(bMergeable);
    }

    return pList;
}

// The damage branch of CNWSCreature::GetTotalEffectBonus (8193.37.17), except that per damage type it keeps the best
// enhancement and adds every other weapon damage bonus, where the engine keeps only the one with the highest Rank.
static int32_t GetTotalDamageBonus(CNWSCreature *pCreature, CNWSObject *pObject, BOOL bElementalDamage, BOOL bForceMax, BOOL bOffHand)
{
    constexpr uint32_t NUM_DAMAGE_INDEXES = 32;
    constexpr int32_t NUM_MISC_BONUSES = 50;
    constexpr uint32_t PHYSICAL_DAMAGE_FLAGS = 7;
    constexpr int32_t DAMAGE_BONUS_MISC = 0, DAMAGE_BONUS_ONHAND = 1, DAMAGE_BONUS_CWEAPON1 = 3, DAMAGE_BONUS_UNARMED = 7;
    constexpr int32_t ATTACK_TYPE_ADDITIONAL_WEAPON = 6, ATTACK_TYPE_ADDITIONAL_UNARMED = 8;
    constexpr int32_t CRACE_INVALID_RACE = 28;
    constexpr int32_t ATTACK_RESULT_CRITICAL_HIT = 3, ATTACK_RESULT_DEVASTATING_CRITICAL = 10;

    struct MiscBonus { int32_t nSpellId = -1; int32_t nRow = -1; uint32_t nFlags = ~0u; };
    // Per damage index: the best enhancement row and the rows that add.
    static std::array<int32_t, NUM_DAMAGE_INDEXES> s_bestRow;
    static std::array<std::vector<int32_t>, NUM_DAMAGE_INDEXES> s_stackingRows;

    static const CExoString sRank = "Rank", sNumDice = "NumDice", sDie = "Die";

    auto *pRules = Globals::Rules();
    auto *pStats = pCreature->m_pStats;
    auto *pAttack = pCreature->m_pcCombatRound->GetAttack(pCreature->m_pcCombatRound->m_nCurrentAttack);

    int32_t nAttackType = pAttack->m_nWeaponAttackType;
    if (!nAttackType)
        nAttackType = bOffHand ? 2 : 1;

    int32_t nRace = -1, nLawChaos = -1, nGoodEvil = -1;
    if (pObject)
    {
        auto *pTarget = Utils::AsNWSCreature(pObject);
        if (!pTarget)
            if (auto *pAoE = Utils::AsNWSAreaOfEffectObject(pObject))
                pTarget = Globals::AppManager()->m_pServerExoApp->GetCreatureByGameObjectID(pAoE->m_oidCreator);

        if (pTarget && pTarget->m_pStats)
        {
            nRace = pTarget->m_pStats->m_nRace;
            nLawChaos = pTarget->m_pStats->GetSimpleAlignmentLawChaos();
            nGoodEvil = pTarget->m_pStats->GetSimpleAlignmentGoodEvil();
        }
    }

    auto *pDamageTable = pRules->m_p2DArrays->GetDamageTable();
    if (!pDamageTable)
        return 0;

    auto GetRank = [&](int32_t nRow) -> int32_t
    {
        int32_t nRank = 0;
        pDamageTable->GetINTEntry(nRow, sRank, &nRank);
        return nRank;
    };

    std::array<int32_t, NUM_DAMAGE_INDEXES> weaponPenalty;
    std::array<MiscBonus, NUM_MISC_BONUSES> miscBonus, miscPenalty;
    s_bestRow.fill(-1);
    weaponPenalty.fill(-1);
    for (auto &rows : s_stackingRows)
        rows.clear();

    auto KeepBest = [&](int32_t &nStored, int32_t nRow, int32_t nRank)
    {
        if (nRank > GetRank(nStored))
            nStored = nRow;
    };

    auto AddWeaponBonus = [&](uint32_t nIndex, int32_t nRow, int32_t nRank, bool bStacks)
    {
        if (!bStacks)
            KeepBest(s_bestRow[nIndex], nRow, nRank);
        else if (nRank > 0)
            s_stackingRows[nIndex].push_back(nRow);
    };

    auto AddMisc = [&](std::array<MiscBonus, NUM_MISC_BONUSES> &list, int32_t nSpellId, int32_t nRow, uint32_t nFlags, int32_t nRank)
    {
        if (nSpellId != -1)
        {
            bool bFound = false;
            for (auto &misc : list)
            {
                if (misc.nSpellId == nSpellId && misc.nFlags == nFlags)
                {
                    if (nRank > GetRank(misc.nRow))
                    {
                        misc.nRow = nRow;
                        return;
                    }
                    bFound = true;
                }
            }
            if (bFound)
                return;
        }

        for (auto &misc : list)
        {
            if (misc.nRow == -1)
            {
                misc = { nSpellId, nRow, nFlags };
                return;
            }
        }
    };

    auto PassesDamageTypeGate = [&](uint32_t nIndex)
    {
        return (nIndex <= 2 && !bElementalDamage) || (nIndex > 2 && bElementalDamage == 1);
    };

    for (int32_t i = pStats->m_nDamageBonusPtr; i < pCreature->m_appliedEffects.num; i++)
    {
        auto *pEffect = pCreature->m_appliedEffects.element[i];
        if (pEffect->m_nType < Constants::EffectTrueType::DamageIncrease || pEffect->m_nType > Constants::EffectTrueType::DamageDecrease)
            break;

        const uint32_t nFlags = pEffect->GetInteger(1);
        const int32_t nEffectRace = pEffect->GetInteger(2);
        const int32_t nEffectLawChaos = pEffect->GetInteger(3);
        const int32_t nEffectGoodEvil = pEffect->GetInteger(4);
        const int32_t nSlot = pEffect->GetInteger(5);

        bool bValidSlot = nSlot == nAttackType || nSlot == DAMAGE_BONUS_MISC;
        if (nAttackType == ATTACK_TYPE_ADDITIONAL_WEAPON)
            bValidSlot |= nSlot == DAMAGE_BONUS_ONHAND || nSlot == DAMAGE_BONUS_CWEAPON1;
        else if (nAttackType == ATTACK_TYPE_ADDITIONAL_UNARMED)
            bValidSlot |= nSlot == DAMAGE_BONUS_UNARMED;

        if ((nEffectRace != nRace && nEffectRace != CRACE_INVALID_RACE)
            || (nEffectLawChaos && nEffectLawChaos != nLawChaos)
            || (nEffectGoodEvil && nEffectGoodEvil != nGoodEvil)
            || !bValidSlot)
            continue;

        if (bElementalDamage)
        {
            if (bElementalDamage != 1 || (nFlags & PHYSICAL_DAMAGE_FLAGS))
                continue;
        }
        else if (!(nFlags & PHYSICAL_DAMAGE_FLAGS))
            continue;

        const uint32_t nIndex = pRules->GetDamageIndexFromFlags(nFlags);
        if (nIndex >= NUM_DAMAGE_INDEXES)
            continue;
        const int32_t nRow = pEffect->GetInteger(0);
        const int32_t nRank = GetRank(nRow);

        if (pEffect->m_nType == Constants::EffectTrueType::DamageIncrease)
        {
            if (nSlot == DAMAGE_BONUS_MISC)
                AddMisc(miscBonus, pEffect->m_nSpellId, nRow, nFlags, nRank);
            else
                AddWeaponBonus(nIndex, nRow, nRank, !IsEnhancementEffect(pEffect));
        }
        else if (pEffect->m_nType == Constants::EffectTrueType::DamageDecrease)
        {
            if (nSlot == DAMAGE_BONUS_MISC)
                AddMisc(miscPenalty, pEffect->m_nSpellId, nRow, nFlags, nRank);
            else
                KeepBest(weaponPenalty[nIndex], nRow, nRank);
        }
    }

    // Ammunition properties are read here, not applied as effects.
    if (pAttack->m_bRangedAttack == 1)
    {
        auto *pBaseItems = pRules->m_pBaseItemArray;
        auto *pWeapon = pCreature->m_pInventory->GetItemInSlot(Constants::EquipmentSlot::RightHand);
        auto *pAmmo = pWeapon ? pCreature->m_pInventory->GetItemInSlot(pBaseItems->GetBaseItem(
            pBaseItems->GetBaseItem(pWeapon->m_nBaseItem)->m_nWeaponRanged)->m_nEquipableSlots) : nullptr;

        for (int32_t i = 0; pAmmo && i < pAmmo->m_lstPassiveProperties.num; i++)
        {
            auto *pProperty = pAmmo->GetPassiveProperty(i);
            const uint16_t nName = pProperty->m_nPropertyName;

            uint32_t nIndex;
            if (nName == Constants::ItemProperty::DamageBonus)
                nIndex = pProperty->m_nSubType > 2 ? pProperty->m_nSubType - 2 : pProperty->m_nSubType;
            else if (nName == Constants::ItemProperty::DecreasedDamage)
                nIndex = pRules->GetDamageIndexFromFlags(pWeapon->GetDamageFlags());
            else
                nIndex = pProperty->m_nParam1Value > 2 ? pProperty->m_nParam1Value - 2 : pProperty->m_nParam1Value;

            if (!PassesDamageTypeGate(nIndex) || nIndex >= NUM_DAMAGE_INDEXES)
                continue;

            bool bApplies = false;
            switch (nName)
            {
                case Constants::ItemProperty::DamageBonus:
                    bApplies = true;
                    break;
                case Constants::ItemProperty::DamageBonusVSAlignmentGroup:
                    bApplies = pProperty->m_nSubType == nLawChaos || pProperty->m_nSubType == nGoodEvil;
                    break;
                case Constants::ItemProperty::DamageBonusVSRacialGroup:
                    bApplies = pProperty->m_nSubType == nRace;
                    break;
                case Constants::ItemProperty::DamageBonusVSSpecificAlignment:
                {
                    int32_t nAlignment = nLawChaos == 2 ? 0 : (nLawChaos == 3 ? 6 : 3);
                    if (nGoodEvil != 4)
                        nAlignment += 1 + (nGoodEvil == 5);
                    bApplies = pProperty->m_nSubType == nAlignment;
                    break;
                }
                case Constants::ItemProperty::DecreasedDamage:
                    if (pProperty->m_nCostTableValue > weaponPenalty[nIndex])
                        weaponPenalty[nIndex] = pProperty->m_nCostTableValue;
                    break;
                default:
                    break;
            }

            if (bApplies)
                AddWeaponBonus(nIndex, pProperty->m_nCostTableValue, GetRank(pProperty->m_nCostTableValue), true);
        }
    }

    const bool bCritical = pAttack->m_nAttackResult == ATTACK_RESULT_CRITICAL_HIT || pAttack->m_nAttackResult == ATTACK_RESULT_DEVASTATING_CRITICAL;
    auto Roll = [&](int32_t nRow) -> int32_t
    {
        int32_t nNumDice = 0, nDie = 0, nDamage = 0;
        pDamageTable->GetINTEntry(nRow, sNumDice, &nNumDice);
        pDamageTable->GetINTEntry(nRow, sDie, &nDie);

        if (bForceMax == 1)
        {
            nDamage = nNumDice ? nDie * nNumDice : nDie;
            if (bCritical)
                nDamage *= pStats->GetCriticalHitMultiplier(bOffHand);
        }
        else if (bCritical)
        {
            for (int32_t i = 0; i < pStats->GetCriticalHitMultiplier(bOffHand); i++)
                nDamage += nNumDice ? pRules->RollDice(nNumDice, nDie) : nDie;
        }
        else
            nDamage = nNumDice ? pRules->RollDice(nNumDice, nDie) : nDie;

        return nDamage;
    };

    int32_t nBonus = 0, nPenalty = 0;
    for (uint32_t nIndex = 0; nIndex < NUM_DAMAGE_INDEXES; nIndex++)
    {
        const uint32_t nFlag = 1u << nIndex;
        if (s_bestRow[nIndex] != -1 || !s_stackingRows[nIndex].empty())
        {
            int32_t nDamage = s_bestRow[nIndex] != -1 ? Roll(s_bestRow[nIndex]) : 0;
            for (auto nRow : s_stackingRows[nIndex])
                nDamage += Roll(nRow);

            if (nIndex > 2 && bElementalDamage == 1)
            {
                if (pObject)
                {
                    nDamage = pObject->DoDamageImmunity(pCreature, nDamage, nFlag, bForceMax, true);
                    nDamage = pObject->DoDamageResistance(pCreature, nDamage, nFlag, bForceMax, true, false, pAttack->m_bRangedAttack);
                }
                if (!bForceMax)
                    pAttack->AddDamage(nFlag, nDamage);
            }
            nBonus += nDamage;
        }

        if (weaponPenalty[nIndex] != -1)
        {
            const int32_t nDamage = Roll(weaponPenalty[nIndex]);
            if (bElementalDamage == 1 && nIndex > 2)
                pAttack->AddDamage(nFlag, -nDamage);
            nPenalty += nDamage;
        }
    }

    // Without the ruleset fix the engine checks spell damage bonuses against its last weapon flag, so they skip
    // immunity and resistance.
    const bool bFixMiscFlags = pRules->GetRulesetIntEntry(CRULES_HASHEDSTR("FIX_EFFECTDAMAGEINCREASE_BYPASSING_DR_AND_DI"), 0);
    for (int32_t i = 0; i < NUM_MISC_BONUSES; i++)
    {
        if (miscBonus[i].nRow != -1)
        {
            const uint32_t nFlags = miscBonus[i].nFlags;
            const uint32_t nIndex = pRules->GetDamageIndexFromFlags(nFlags);
            int32_t nDamage = Roll(miscBonus[i].nRow);

            if (bElementalDamage == 1 && nIndex > 2)
            {
                if (pObject)
                {
                    const uint32_t nCheckFlags = bFixMiscFlags ? nFlags : 1u << (NUM_DAMAGE_INDEXES - 1);
                    nDamage = pObject->DoDamageImmunity(pCreature, nDamage, nCheckFlags, bForceMax, true);
                    nDamage = pObject->DoDamageResistance(pCreature, nDamage, nCheckFlags, bForceMax, true, false, pAttack->m_bRangedAttack);
                }
                if (!bForceMax)
                    pAttack->AddDamage(nFlags, nDamage);
            }
            nBonus += nDamage;
        }

        if (miscPenalty[i].nRow != -1)
        {
            const uint32_t nFlags = miscPenalty[i].nFlags;
            const uint32_t nIndex = pRules->GetDamageIndexFromFlags(nFlags);
            const int32_t nDamage = Roll(miscPenalty[i].nRow);

            if (bElementalDamage == 1)
            {
                if (nIndex > 2)
                    pAttack->AddDamage(nFlags, -nDamage);
            }
            else
                nPenalty += nDamage;
        }
    }

    const int32_t nLimit = Globals::AppManager()->m_pServerExoApp->GetDamageBonusLimit();
    return std::min(nBonus, nLimit) - std::min(nPenalty, nLimit);
}
