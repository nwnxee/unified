#include "nwnx.hpp"

#include "API/CGameEffect.hpp"
#include "API/CNWItemProperty.hpp"
#include "API/CNWSCreature.hpp"
#include "API/CNWSItem.hpp"
#include "API/CNWSItemPropertyHandler.hpp"

#include <vector>


namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

// The engine collects the property's effects first and then removes them one by one. Removing one can remove
// another of them (True Seeing or Ultravision ending drops the inactive blindness Darkness left, which carries the
// same item property), and the engine then frees that effect a second time.
static bool IsStillApplied(CNWSCreature *pCreature, CGameEffect *pEffect, uint64_t nId)
{
    for (auto *pApplied : pCreature->m_appliedEffects)
    {
        if (pApplied == pEffect)
            return pApplied->m_nID == nId;
    }
    return false;
}

void FixItemPropertyRemovedStaleEffects() __attribute__((constructor));
void FixItemPropertyRemovedStaleEffects()
{
    if (!Config::Get<bool>("FIX_ITEM_PROPERTY_REMOVED_STALE_EFFECTS", false))
        return;

    LOG_INFO("Removing an item property skips its effects that an earlier removal already freed.");

    static Hooks::Hook s_OnItemPropertyRemovedHook =
            // Virtual: a member pointer would be a vtable slot, so hook the symbol.
            Hooks::HookFunction(Functions::_ZN23CNWSItemPropertyHandler21OnItemPropertyRemovedEP8CNWSItemP15CNWItemPropertyP12CNWSCreaturej,
            +[](CNWSItemPropertyHandler *thisPtr, CNWSItem *pItem, CNWItemProperty *pItemProperty,
                CNWSCreature *pCreature, uint32_t nInventorySlot) -> int32_t
            {
                if (!pItemProperty || !pCreature)
                    return 0;

                std::vector<std::pair<CGameEffect*, uint64_t>> effects;
                for (auto *pEffect : pCreature->m_appliedEffects)
                {
                    if (pEffect->m_nItemPropertySourceId == pItemProperty->m_nID)
                        effects.emplace_back(pEffect, pEffect->m_nID);
                }
                for (auto &[pEffect, nId] : effects)
                {
                    if (IsStillApplied(pCreature, pEffect, nId))
                        pCreature->RemoveEffect(pEffect);
                }

                // As the engine: the property type's own remover, for the types that have one (0x57 is its bound).
                if (pItemProperty->m_nPropertyName > 0x57)
                    return 0;
                auto pRemover = thisPtr->m_pRemoveItemPropertyCommands[pItemProperty->m_nPropertyName];
                if (!pRemover)
                    return 0;
                return (thisPtr->*pRemover)(pItem, pItemProperty, pCreature, nInventorySlot);
            }, Hooks::Order::Final);
}

}
