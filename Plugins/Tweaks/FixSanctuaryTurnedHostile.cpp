#include "nwnx.hpp"

#include "API/CNWSCreature.hpp"
#include "API/CNWVisibilityNode.hpp"


namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;


void FixSanctuaryTurnedHostile() __attribute__((constructor));
void FixSanctuaryTurnedHostile()
{
    if (!Config::Get<bool>("FIX_SANCTUARY_TURNED_HOSTILE", false))
        return;

    LOG_INFO("Sanctuary is recorded for observers that saw the target before turning hostile.");

    // GetInvisible records a sanctuary result through AddToVisibleList, which skips entries that already exist, so an
    // observer that saw the target while neutral never stores it and keeps seeing the target.
    static Hooks::Hook s_AddToVisibleListHook =
            Hooks::HookFunction(&CNWSCreature::AddToVisibleList,
                +[](CNWSCreature *pThis, OBJECT_ID oidCreature, BOOL bSeen, BOOL bHeard, uint8_t nSanctuary, BOOL bInvisible) -> void
                {
                    if (nSanctuary)
                    {
                        if (auto *pNode = pThis->GetVisibleListElement(oidCreature))
                        {
                            pNode->m_nSanctuary = nSanctuary;
                            return;
                        }
                    }
                    s_AddToVisibleListHook->CallOriginal<void>(pThis, oidCreature, bSeen, bHeard, nSanctuary, bInvisible);
                }, Hooks::Order::Early);
}

}
