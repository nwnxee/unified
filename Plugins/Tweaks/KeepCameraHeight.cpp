#include "nwnx.hpp"

#include "API/CNWSMessage.hpp"
#include "API/CNWSObject.hpp"
#include "API/CNWSPlayer.hpp"

#include <unordered_map>


namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

struct CameraHeight
{
    float fHeight;
    ObjectID oidArea;
};
static std::unordered_map<PlayerID, CameraHeight> s_heights;
static PlayerID s_nBodySent = Constants::PLAYERID_INVALIDID;

static Hooks::Hook s_SetHeightHook;
static Hooks::Hook s_AttachHook;
static Hooks::Hook s_UpdateAppearanceHook;
static Hooks::Hook s_GameObjUpdateHook;

void KeepCameraHeight() __attribute__((constructor));
void KeepCameraHeight()
{
    if (!Config::Get<bool>("KEEP_CAMERA_HEIGHT", true))
        return;

    LOG_INFO("The height set by SetCameraHeight() is kept when the player's own body is sent to them anew.");

    s_SetHeightHook = Hooks::HookFunction(&CNWSMessage::SendServerToPlayerCamera_SetHeight,
        +[](CNWSMessage *pThis, CNWSPlayer *pPlayer, float fHeight) -> BOOL
        {
            if (pPlayer)
            {
                auto *pObject = Utils::AsNWSObject(pPlayer->GetGameObject());
                if (pObject && fHeight != 0.0f)
                    s_heights[pPlayer->m_nPlayerID] = {fHeight, pObject->m_oidArea};
                else
                    s_heights.erase(pPlayer->m_nPlayerID);
            }
            return s_SetHeightHook->CallOriginal<BOOL>(pThis, pPlayer, fHeight);
        }, Hooks::Order::Early);

    // AttachCamera() starts at the new target with the client's own height.
    s_AttachHook = Hooks::HookFunction(&CNWSMessage::SendServerToPlayerCamera_Attach,
        +[](CNWSMessage *pThis, CNWSPlayer *pPlayer, ObjectID oidTarget, BOOL bFindClearView) -> BOOL
        {
            if (pPlayer)
                s_heights.erase(pPlayer->m_nPlayerID);
            return s_AttachHook->CallOriginal<BOOL>(pThis, pPlayer, oidTarget, bFindClearView);
        }, Hooks::Order::Early);

    s_UpdateAppearanceHook = Hooks::HookFunction(&CNWSMessage::WriteGameObjUpdate_UpdateAppearance,
        +[](CNWSMessage *pThis, CNWSObject *pObject, CLastUpdateObject *pLastUpdate, uint32_t nUpdates, CNWSPlayer *pPlayer) -> void
        {
            if (pPlayer && pObject && pObject->m_idSelf == pPlayer->m_oidNWSObject)
                s_nBodySent = pPlayer->m_nPlayerID;
            s_UpdateAppearanceHook->CallOriginal<void>(pThis, pObject, pLastUpdate, nUpdates, pPlayer);
        }, Hooks::Order::Early);

    // The client gives the camera its own height back with the new body: the height follows right behind it, before the
    // client can draw a frame.
    s_GameObjUpdateHook = Hooks::HookFunction(&CNWSMessage::SendServerToPlayerGameObjUpdate,
        +[](CNWSMessage *pThis, CNWSPlayer *pPlayer, ObjectID oidObject, int32_t nMessageLimit) -> BOOL
        {
            s_nBodySent = Constants::PLAYERID_INVALIDID;
            const BOOL bRet = s_GameObjUpdateHook->CallOriginal<BOOL>(pThis, pPlayer, oidObject, nMessageLimit);
            if (!pPlayer || s_nBodySent != pPlayer->m_nPlayerID)
                return bRet;

            if (auto it = s_heights.find(pPlayer->m_nPlayerID); it != s_heights.end())
            {
                auto *pObject = Utils::AsNWSObject(pPlayer->GetGameObject());
                if (pObject && pObject->m_oidArea == it->second.oidArea)
                    s_SetHeightHook->CallOriginal<BOOL>(pThis, pPlayer, it->second.fHeight);
                else
                    s_heights.erase(it); // a new area starts with the client's own height
            }
            return bRet;
        }, Hooks::Order::Early);
}

}
