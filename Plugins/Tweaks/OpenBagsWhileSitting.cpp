#include "nwnx.hpp"

#include "API/CAppManager.hpp"
#include "API/CNWBaseItem.hpp"
#include "API/CNWBaseItemArray.hpp"
#include "API/CNWRules.hpp"
#include "API/CNWSCreature.hpp"
#include "API/CNWSItem.hpp"
#include "API/CNWSMessage.hpp"
#include "API/CNWSObjectActionNode.hpp"
#include "API/CNWSPlayer.hpp"
#include "API/CNWSPlayerContainerGUI.hpp"
#include "API/CNWSPlayerInventoryGUI.hpp"
#include "API/CServerExoApp.hpp"


namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

static constexpr uint32_t ACTION_SIT = 0x39;

static CNWSPlayer *s_pInputPlayer = nullptr;

// A queued use action never runs behind the sit action, and clearing the sit stands the player up.
static bool ToggleBagWhileSitting(CNWSObject *pObject, OBJECT_ID oidItem)
{
    auto *pPlayer = s_pInputPlayer;
    if (!pPlayer || pPlayer->m_oidNWSObject != pObject->m_idSelf)
        return false;

    auto *pCreature = Utils::AsNWSCreature(pObject);
    if (!pCreature || pCreature->m_oidSittingObject == Constants::OBJECT_INVALID)
        return false;
    auto *pAction = pCreature->m_lQueuedActions.GetHead();
    if (!pAction || pAction->m_nActionId != ACTION_SIT)
        return false;
    if (!pCreature->m_bAbleToModifyActionQueue || pCreature->GetDead() || pCreature->GetIsPCDying())
        return false;
    // Paralysis, stun, sleep and petrify take the hands away.
    constexpr uint16_t needed = Constants::AIState::IsAlive | Constants::AIState::CanUseHands;
    if ((pCreature->m_nAIState & needed) != needed)
        return false;

    auto *pItem = Globals::AppManager()->m_pServerExoApp->GetItemByGameObjectID(oidItem);
    if (!pItem)
        return false;
    auto *pBaseItem = Globals::Rules()->m_pBaseItemArray->GetBaseItem(pItem->m_nBaseItem);
    if (!pBaseItem || !pBaseItem->m_bContainer)
        return false;

    // Only bags the sitter carries.
    if (pItem->m_oidPossessor != pCreature->m_idSelf)
        return false;

    // As CNWSObject::AIActionUseObject: a click on the bag already shown closes it.
    auto *pGUI = pPlayer->m_pInventoryGUI;
    if (pGUI && pGUI->m_pContainerGUI && pGUI->m_pContainerGUI->m_oidOpen == oidItem)
        pItem->CloseInventory(pCreature->m_idSelf, true);
    else
        pItem->OpenInventory(pCreature->m_idSelf);
    return true;
}

void OpenBagsWhileSitting() __attribute__((constructor));
void OpenBagsWhileSitting()
{
    if (!Config::Get<bool>("OPEN_BAGS_WHILE_SITTING", false))
        return;

    LOG_INFO("Players sitting on a seat can open and close their bags without standing up.");

    // Only the player's own click: ActionInteractObject also reaches AddUseObjectAction.
    static Hooks::Hook s_HandlePlayerToServerInputMessageHook = Hooks::HookFunction(
            &CNWSMessage::HandlePlayerToServerInputMessage,
            +[](CNWSMessage *thisPtr, CNWSPlayer *pPlayer, uint8_t nMinor) -> BOOL
            {
                auto *pPrevious = s_pInputPlayer;
                s_pInputPlayer = pPlayer;
                auto retVal = s_HandlePlayerToServerInputMessageHook->CallOriginal<BOOL>(thisPtr, pPlayer, nMinor);
                s_pInputPlayer = pPrevious;
                return retVal;
            }, Hooks::Order::Early);

    static Hooks::Hook s_AddUseObjectActionHook = Hooks::HookFunction(&CNWSObject::AddUseObjectAction,
            +[](CNWSObject *thisPtr, OBJECT_ID oidObjectToUse) -> BOOL
            {
                if (ToggleBagWhileSitting(thisPtr, oidObjectToUse))
                    return true;
                return s_AddUseObjectActionHook->CallOriginal<BOOL>(thisPtr, oidObjectToUse);
            }, Hooks::Order::Early);
}

}
