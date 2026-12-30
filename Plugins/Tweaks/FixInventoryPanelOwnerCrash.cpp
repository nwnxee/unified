#include "nwnx.hpp"

#include "API/CAppManager.hpp"
#include "API/CNWSCreature.hpp"
#include "API/CNWSMessage.hpp"
#include "API/CNWSPlayer.hpp"
#include "API/CNWSPlayerInventoryGUI.hpp"
#include "API/CServerExoApp.hpp"

namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

static void CloseOrphanedPanel(CNWSMessage *pMessage, CNWSPlayer *pPlayer, CNWSPlayerInventoryGUI *pInventory)
{
    if (!pInventory || !pInventory->m_bGuiInventoryOpen ||
        pInventory->m_oidInventoryOwner == Constants::OBJECT_INVALID ||
        pInventory->m_oidInventoryOwner == pPlayer->m_oidNWSObject ||
        Globals::AppManager()->m_pServerExoApp->GetCreatureByGameObjectID(pInventory->m_oidInventoryOwner))
        return;

    LOG_WARNING("Closed the inventory panel of player 0x%08x, its owner 0x%08x is not a creature.",
                pPlayer->m_oidNWSObject, pInventory->m_oidInventoryOwner);
    pMessage->SendPlayerToServerGuiInventory_Status(pPlayer, false, pInventory->m_oidInventoryOwner);
    pInventory->SetOpen(false);
}

void FixInventoryPanelOwnerCrash() __attribute__((constructor));
void FixInventoryPanelOwnerCrash()
{
    if (!Config::Get<bool>("FIX_INVENTORY_PANEL_OWNER_CRASH", false))
        return;

    LOG_INFO("An open inventory panel whose owner is not a creature will be closed instead of crashing the server.");

    // Before the update is begun: every message shares one write buffer, so a message sent while the update is written
    // throws away what it holds already, such as the removal of the very creature whose panel this was.
    static Hooks::Hook s_GameObjUpdateHook = Hooks::HookFunction(&CNWSMessage::SendServerToPlayerGameObjUpdate,
        +[](CNWSMessage *pMessage, CNWSPlayer *pPlayer, ObjectID oidObjectToUpdate, int32_t nMessageLimit) -> BOOL
        {
            if (pPlayer)
            {
                CloseOrphanedPanel(pMessage, pPlayer, pPlayer->m_pInventoryGUI);
                CloseOrphanedPanel(pMessage, pPlayer, pPlayer->m_pOtherInventoryGUI);
            }
            return s_GameObjUpdateHook->CallOriginal<BOOL>(pMessage, pPlayer, oidObjectToUpdate, nMessageLimit);
        }, Hooks::Order::Earliest);
}

}
