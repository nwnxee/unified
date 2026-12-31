#include "Events.hpp"
#include "API/CNWSPlayer.hpp"
#include "API/CNWSMessage.hpp"
#include "API/CNWSCreature.hpp"
#include "API/CAppManager.hpp"
#include "API/CServerExoApp.hpp"
#include "API/CServerExoAppInternal.hpp"
#include "API/CPathfindInformation.hpp"
#include "API/CLastUpdateObject.hpp"

#include <chrono>

namespace Events {

using namespace NWNXLib;
using namespace NWNXLib::API;
using namespace NWNXLib::API::Constants;

static Hooks::Hook s_HandlePlayerToServerInputWalkToWaypointHook;
static Hooks::Hook s_AddAttackActionsHook;
static Hooks::Hook s_AddMoveToPointActionToFrontHook;
static Hooks::Hook s_AddCastSpellActionsHook;
static Hooks::Hook s_HandlePlayerToServerInputMessageHook;
static Hooks::Hook s_HandlePlayerToServerInventoryMessageHook;
static Hooks::Hook s_MainLoopHook;

static int32_t HandlePlayerToServerInputWalkToWaypointHook(CNWSMessage*, CNWSPlayer*);
static int32_t AddAttackActionsHook(CNWSCreature*, ObjectID, int32_t, int32_t, int32_t);
static int32_t AddMoveToPointActionToFrontHook(CNWSCreature*, uint16_t, Vector, ObjectID, ObjectID, int32_t, float,
                                               float, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static int32_t AddCastSpellActionsHook(CNWSCreature*, uint32_t, int32_t, int32_t, int32_t, int32_t, Vector, ObjectID,
                                       int32_t, int32_t, int32_t, uint8_t, int32_t, int32_t, int32_t, uint8_t);
static int32_t HandlePlayerToServerInputMessageHook(CNWSMessage*, CNWSPlayer*, uint8_t);
static int32_t HandlePlayerToServerInventoryMessageHook(CNWSMessage*, CNWSPlayer*, uint8_t);
static int32_t MainLoopHook(CServerExoAppInternal*);

void InputEvents() __attribute__((constructor));
void InputEvents()
{
    InitOnFirstSubscribe("NWNX_ON_INPUT_WALK_TO_WAYPOINT_.*", []() {
        s_HandlePlayerToServerInputWalkToWaypointHook = Hooks::HookFunction(
                &CNWSMessage::HandlePlayerToServerInputWalkToWaypoint,
                &HandlePlayerToServerInputWalkToWaypointHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_ATTACK_OBJECT_.*", []() {
        s_AddAttackActionsHook = Hooks::HookFunction(&CNWSCreature::AddAttackActions,
                                              &AddAttackActionsHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_FORCE_MOVE_TO_OBJECT_.*", []() {
        s_AddMoveToPointActionToFrontHook = Hooks::HookFunction(
                &CNWSCreature::AddMoveToPointActionToFront,
                &AddMoveToPointActionToFrontHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_CAST_SPELL_.*", []() {
        s_AddCastSpellActionsHook = Hooks::HookFunction(&CNWSCreature::AddCastSpellActions,
                                                 &AddCastSpellActionsHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_DRIVE_.*", []() {
        s_MainLoopHook = Hooks::HookFunction(&CServerExoAppInternal::MainLoop, &MainLoopHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_(KEYBOARD|DRIVE|TOGGLE_PAUSE|EMOTE)_.*", []() {
        s_HandlePlayerToServerInputMessageHook = Hooks::HookFunction(
                &CNWSMessage::HandlePlayerToServerInputMessage,
                &HandlePlayerToServerInputMessageHook, Hooks::Order::Early);
    });

    InitOnFirstSubscribe("NWNX_ON_INPUT_DROP_ITEM_.*", []() {
        s_HandlePlayerToServerInventoryMessageHook = Hooks::HookFunction(
                &CNWSMessage::HandlePlayerToServerInventoryMessage,
                &HandlePlayerToServerInventoryMessageHook, Hooks::Order::Early);
    });
}

int32_t HandlePlayerToServerInputWalkToWaypointHook(CNWSMessage *pMessage, CNWSPlayer *pPlayer)
{
    int32_t retVal;

    int offset = 0;
    std::string oidArea = Utils::ObjectIDToString(Utils::PeekMessage<ObjectID>(pMessage, offset) & 0x7FFFFFFF);
        offset += sizeof(ObjectID);
    std::string posX = std::to_string(Utils::PeekMessage<float>(pMessage, offset));
        offset += sizeof(float);
    std::string posY = std::to_string(Utils::PeekMessage<float>(pMessage, offset));
        offset += sizeof(float);
    std::string posZ = std::to_string(Utils::PeekMessage<float>(pMessage, offset));
        offset += sizeof(float);
    auto clientPath = Utils::PeekMessage<uint8_t>(pMessage, offset);
        offset += sizeof(int32_t) + sizeof(int16_t); // Yep
    std::string runToPoint = std::to_string((bool)(Utils::PeekMessage<uint8_t>(pMessage, offset) & 0x10));

    auto PushAndSignal = [&](const std::string& ev) -> bool {
        PushEventData("AREA", oidArea);
        PushEventData("POS_X", posX);
        PushEventData("POS_Y", posY);
        PushEventData("POS_Z", posZ);
        PushEventData("RUN_TO_POINT", runToPoint);

        return SignalEvent(ev, pPlayer->m_oidNWSObject);
    };

    if (PushAndSignal("NWNX_ON_INPUT_WALK_TO_WAYPOINT_BEFORE"))
    {
        retVal = s_HandlePlayerToServerInputWalkToWaypointHook->CallOriginal<int32_t>(pMessage, pPlayer);
    }
    else
    {
        Utils::ClearReadMessage();
        retVal = false;

        if (auto *pCreature = Utils::AsNWSCreature(Utils::GetGameObject(pPlayer->m_oidNWSObject)))
        {
            pCreature->TerminateClientSidePath(clientPath);
        }
    }

    PushAndSignal("NWNX_ON_INPUT_WALK_TO_WAYPOINT_AFTER");

    return retVal;
}

int32_t AddAttackActionsHook(CNWSCreature *pCreature, ObjectID oidTarget,
        int32_t bPassive, int32_t bClearAllActions, int32_t bAddToFront)
{
    int32_t retVal;
    auto PushAndSignal = [&](const std::string& ev) -> bool {
        PushEventData("TARGET", Utils::ObjectIDToString(oidTarget));
        PushEventData("PASSIVE", std::to_string(bPassive));
        PushEventData("CLEAR_ALL_ACTIONS", std::to_string(bClearAllActions));
        PushEventData("ADD_TO_FRONT", std::to_string(bAddToFront));

        return SignalEvent(ev, pCreature->m_idSelf);
    };

    if (PushAndSignal("NWNX_ON_INPUT_ATTACK_OBJECT_BEFORE"))
    {
        retVal = s_AddAttackActionsHook->CallOriginal<int32_t>(pCreature, oidTarget, bPassive, bClearAllActions, bAddToFront);
    }
    else
    {
        retVal = false;
    }

    PushAndSignal("NWNX_ON_INPUT_ATTACK_OBJECT_AFTER");

    return retVal;
}

int32_t AddMoveToPointActionToFrontHook(CNWSCreature *pCreature, uint16_t nGroupId, Vector vNewWalkPosition,
        ObjectID oidNewWalkArea, ObjectID oidObjectMovingTo, int32_t bRunToPoint, float fRange, float fTimeout,
        int32_t bClientMoving, int32_t nClientPathNumber, int32_t nMoveToPosition, int32_t nMoveMode, int32_t bStraightLine,
        int32_t bCheckedActionPoint)
{
    int32_t retVal;
    if (oidObjectMovingTo != Constants::OBJECT_INVALID)
    {
        retVal = s_AddMoveToPointActionToFrontHook->CallOriginal<int32_t>(
                pCreature, nGroupId, vNewWalkPosition, oidNewWalkArea, oidObjectMovingTo, bRunToPoint, fRange, fTimeout,
                bClientMoving, nClientPathNumber, nMoveToPosition, nMoveMode, bStraightLine, bCheckedActionPoint);
    }
    else
    {
        PushEventData("TARGET", Utils::ObjectIDToString(oidObjectMovingTo));
        SignalEvent("NWNX_ON_INPUT_FORCE_MOVE_TO_OBJECT_BEFORE", pCreature->m_idSelf);
        retVal = s_AddMoveToPointActionToFrontHook->CallOriginal<int32_t>(
                pCreature, nGroupId, vNewWalkPosition, oidNewWalkArea, oidObjectMovingTo, bRunToPoint, fRange, fTimeout,
                bClientMoving, nClientPathNumber, nMoveToPosition, nMoveMode, bStraightLine, bCheckedActionPoint);
        PushEventData("TARGET", Utils::ObjectIDToString(oidObjectMovingTo));
        SignalEvent("NWNX_ON_INPUT_FORCE_MOVE_TO_OBJECT_AFTER", pCreature->m_idSelf);
    }

    return retVal;
}

int32_t AddCastSpellActionsHook(CNWSCreature *pCreature, uint32_t nSpellId, int32_t nMultiClass, int32_t nDomainLevel,
        int32_t nMetaType, int32_t bSpontaneousCast, Vector vTargetLocation, ObjectID oidTarget, int32_t bAreaTarget, int32_t bAddToFront,
        int32_t bFake, uint8_t nProjectilePathType, int32_t bInstant, int32_t bAllowPolymorphedCast, int32_t nFeat, uint8_t nCasterLevel)
{
    int32_t retVal;
    auto PushAndSignal = [&](const std::string& ev) -> bool {
        PushEventData("TARGET", Utils::ObjectIDToString(oidTarget));
        PushEventData("SPELL_ID", std::to_string(nSpellId));
        PushEventData("DOMAIN_LEVEL", std::to_string(nDomainLevel));
        PushEventData("META_TYPE", std::to_string(nMetaType));
        PushEventData("INSTANT", std::to_string(bInstant));
        PushEventData("PROJECTILE_PATH", std::to_string(nProjectilePathType));
        PushEventData("MULTICLASS", std::to_string(nMultiClass));
        PushEventData("SPONTANEOUS", std::to_string(bSpontaneousCast));
        PushEventData("FAKE", std::to_string(bFake));
        PushEventData("FEAT", std::to_string(nFeat));
        PushEventData("CASTER_LEVEL", std::to_string(nCasterLevel));

        PushEventData("IS_AREA_TARGET", std::to_string(bAreaTarget));
        PushEventData("POS_X", std::to_string(vTargetLocation.x));
        PushEventData("POS_Y", std::to_string(vTargetLocation.y));
        PushEventData("POS_Z", std::to_string(vTargetLocation.z));

        return SignalEvent(ev, pCreature->m_idSelf);
    };

    if (PushAndSignal("NWNX_ON_INPUT_CAST_SPELL_BEFORE"))
    {
        retVal = s_AddCastSpellActionsHook->CallOriginal<int32_t>(pCreature, nSpellId, nMultiClass, nDomainLevel,
                nMetaType, bSpontaneousCast, vTargetLocation, oidTarget, bAreaTarget, bAddToFront, bFake, nProjectilePathType,
                bInstant, bAllowPolymorphedCast, nFeat, nCasterLevel);
    }
    else
    {
        retVal = false;
    }

    PushAndSignal("NWNX_ON_INPUT_CAST_SPELL_AFTER");

    return retVal;
}

static constexpr uint8_t DRIVE_STRAFE = 0x04 | 0x08; // left and right

struct DriveState
{
    uint8_t nFlags = 0;
    bool bNoStrafe = false;
};
// Only holds creatures whose player has a movement key down.
static std::unordered_map<ObjectID, DriveState> s_driveStates;

int32_t MainLoopHook(CServerExoAppInternal *pThis)
{
    static std::chrono::steady_clock::time_point s_last;
    const auto now = std::chrono::steady_clock::now();
    if (s_driveStates.empty() || now - s_last < std::chrono::milliseconds(25))
        return s_MainLoopHook->CallOriginal<int32_t>(pThis);
    s_last = now;

    auto *pServerExoApp = Globals::AppManager()->m_pServerExoApp;
    for (auto it = s_driveStates.begin(); it != s_driveStates.end();)
    {
        auto *pCreature = Utils::AsNWSCreature(Utils::GetGameObject(it->first));
        auto *pPlayer = pCreature ? pServerExoApp->GetClientObjectByObjectId(it->first) : nullptr;
        // Logged out or controlling another creature: no key release will come for this one.
        if (!pPlayer)
        {
            it = s_driveStates.erase(it);
            continue;
        }

        auto *pLUO = it->second.bNoStrafe ? pPlayer->GetLastUpdateObject(it->first) : nullptr;
        if (pLUO && pCreature->m_pcPathfindInformation)
        {
            // The client sidesteps on its own, again every 0.25 s; path number 0 makes it take the server's path instead.
            pCreature->m_pcPathfindInformation->m_nClientPathNumber = 0;
            pLUO->m_vPosition = {};
            pLUO->m_vWalkTo = {};
            pLUO->m_nPlayerPathNumber = 0xFF;
            pLUO->m_nAnimation = -1;
            pServerExoApp->GetNWSMessage()->SendServerToPlayerGameObjUpdate(pPlayer, it->first, 400);
        }
        ++it;
    }

    return s_MainLoopHook->CallOriginal<int32_t>(pThis);
}

// Returns false if the sideways movement has to be stopped.
static bool SignalDrive(ObjectID oidPlayer, uint8_t nFlags)
{
    const auto it = s_driveStates.find(oidPlayer);
    const auto state = it != s_driveStates.end() ? it->second : DriveState{};
    if (state.nFlags == nFlags)
        return !state.bNoStrafe;

    auto PushAndSignal = [&](const std::string& ev) -> bool {
        PushEventData("FLAGS", std::to_string(nFlags));

        return SignalEvent(ev, oidPlayer);
    };

    const bool bNoStrafe = !PushAndSignal("NWNX_ON_INPUT_DRIVE_BEFORE") && (nFlags & DRIVE_STRAFE);

    if (nFlags)
        s_driveStates[oidPlayer] = {nFlags, bNoStrafe};
    else
        s_driveStates.erase(oidPlayer);

    PushAndSignal("NWNX_ON_INPUT_DRIVE_AFTER");

    return !bNoStrafe;
}

int32_t HandlePlayerToServerInputMessageHook(CNWSMessage *pMessage, CNWSPlayer *pPlayer, uint8_t nMinor)
{
    static std::unordered_map<ObjectID, bool> skipDriveActionEvent;

    switch (nMinor)
    {
        case Constants::MessageInputMinor::TurnOnSpot:
        {
            auto *pCreature = Utils::AsNWSCreature(Utils::GetGameObject(pPlayer->m_oidNWSObject));

            if (!pCreature)
                return s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);

            int32_t retVal;
            auto floatX = Utils::PeekMessage<float>(pMessage, 0);
            auto floatY = Utils::PeekMessage<float>(pMessage, 4);

            Vector oldOrientation = pCreature->m_vOrientation;
            Vector newOrientation = {floatX, floatY, 0.0f};
            bool bClockwise = oldOrientation.y * newOrientation.x > oldOrientation.x * newOrientation.y;

            auto PushAndSignal = [&](const std::string& ev) -> bool {
                PushEventData("KEY", bClockwise ? "D" : "A");

                return SignalEvent(ev, pPlayer->m_oidNWSObject);
            };

            PushAndSignal("NWNX_ON_INPUT_KEYBOARD_BEFORE");
            retVal = s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            PushAndSignal("NWNX_ON_INPUT_KEYBOARD_AFTER");

            return retVal;
        }

        case Constants::MessageInputMinor::DriveControl:
        {
            const auto driveFlags = Utils::PeekMessage<uint8_t>(pMessage, 14);

            // The hook is shared: s_MainLoopHook is only set once something subscribes to the drive events.
            if (s_MainLoopHook && pMessage->m_nReadBufferPtr + 15 <= pMessage->m_nReadBufferSize &&
                Utils::AsNWSCreature(Utils::GetGameObject(pPlayer->m_oidNWSObject)) &&
                !SignalDrive(pPlayer->m_oidNWSObject, driveFlags))
            {
                auto *pData = pMessage->m_pnReadBuffer + pMessage->m_nReadBufferPtr;
                pData[13] = 0; // path number
                pData[14] &= ~DRIVE_STRAFE;
            }

            if (skipDriveActionEvent[pPlayer->m_oidNWSObject])
                return s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);

            int32_t retVal;
            std::string key;

            switch (driveFlags)
            {
                case 2: key = "S"; break;
                case 3: key = "W"; break;
                case 4: key = "Q"; break;
                case 8: key = "E"; break;

                default:
                    return s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            }

            skipDriveActionEvent[pPlayer->m_oidNWSObject] = true;

            auto PushAndSignal = [&](const std::string& ev) -> bool {
                PushEventData("KEY", key);

                return SignalEvent(ev, pPlayer->m_oidNWSObject);
            };

            PushAndSignal("NWNX_ON_INPUT_KEYBOARD_BEFORE");
            retVal = s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            PushAndSignal("NWNX_ON_INPUT_KEYBOARD_AFTER");

            return retVal;
        }

        case Constants::MessageInputMinor::AbortDriveControl:
        {
            skipDriveActionEvent[pPlayer->m_oidNWSObject] = false;
            if (s_MainLoopHook)
                SignalDrive(pPlayer->m_oidNWSObject, 0);
            return s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
        }

        case Constants::MessageInputMinor::TogglePauseRequest:
        {
            int32_t retVal;

            auto PushAndSignal = [&](const std::string& ev) -> bool {
                PushEventData("PAUSE_STATE", std::to_string(!Globals::AppManager()->m_pServerExoApp->GetPauseState(2/*DM Pause*/)));

                return SignalEvent(ev, pPlayer->m_oidNWSObject);
            };

            if (PushAndSignal("NWNX_ON_INPUT_TOGGLE_PAUSE_BEFORE"))
            {
                retVal = s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            }
            else
            {
                Utils::ClearReadMessage();
                retVal = false;
            }

            PushAndSignal("NWNX_ON_INPUT_TOGGLE_PAUSE_AFTER");

            return retVal;
        }

        case Constants::MessageInputMinor::PlayAnimation:
        {
            int32_t retVal;
            int32_t offset = 0;

            auto animation = Utils::PeekMessage<uint16_t>(pMessage, offset);
            /*
            offset += sizeof(uint16_t);
            auto oidTarget = Utils::PeekMessage<ObjectID>(pMessage, offset);
            offset += sizeof(ObjectID);
            */

            auto PushAndSignal = [&](const std::string& ev) -> bool {
                PushEventData("ANIMATION", std::to_string(animation));
                //PushEventData("TARGET", Utils::ObjectIDToString(oidTarget));

                return SignalEvent(ev, pPlayer->m_oidNWSObject);
            };

            if (PushAndSignal("NWNX_ON_INPUT_EMOTE_BEFORE"))
            {
                retVal = s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            }
            else
            {
                Utils::ClearReadMessage();
                retVal = false;
            }

            PushAndSignal("NWNX_ON_INPUT_EMOTE_AFTER");

            return retVal;
        }

        default:
            return s_HandlePlayerToServerInputMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
    }
}

int32_t HandlePlayerToServerInventoryMessageHook(CNWSMessage *pMessage, CNWSPlayer *pPlayer, uint8_t nMinor)
{
    switch (nMinor)
    {
        case Constants::MessageInventoryMinor::Drop:
        {
            int32_t retVal, offset = 0;
            ObjectID oidItem = Utils::PeekMessage<ObjectID>(pMessage, offset) & 0x7FFFFFFF; offset += sizeof(ObjectID);
            std::string sX = std::to_string(Utils::PeekMessage<float>(pMessage, offset)); offset += sizeof(float);
            std::string sY = std::to_string(Utils::PeekMessage<float>(pMessage, offset)); offset += sizeof(float);
            std::string sZ = std::to_string(Utils::PeekMessage<float>(pMessage, offset));

            auto PushAndSignal = [&](const std::string& ev) -> bool {
                PushEventData("ITEM", Utils::ObjectIDToString(oidItem));
                PushEventData("POS_X", sX);
                PushEventData("POS_Y", sY);
                PushEventData("POS_Z", sZ);
                return SignalEvent(ev, pPlayer->m_oidNWSObject);
            };

            if (PushAndSignal("NWNX_ON_INPUT_DROP_ITEM_BEFORE"))
            {
                retVal = s_HandlePlayerToServerInventoryMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
            }
            else
            {
                Utils::ClearReadMessage();
                pMessage->SendServerToPlayerInventory_DropCancel(pPlayer->m_nPlayerID, oidItem);
                retVal = true;
            }

            PushAndSignal("NWNX_ON_INPUT_DROP_ITEM_AFTER");

            return retVal;
        }

        default:
            return s_HandlePlayerToServerInventoryMessageHook->CallOriginal<int32_t>(pMessage, pPlayer, nMinor);
    }
}

}
