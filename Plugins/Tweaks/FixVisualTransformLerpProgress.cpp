#include "nwnx.hpp"

#include "API/CNWMessage.hpp"
#include "API/CNWSPlayer.hpp"
#include "API/ObjectVisualTransformData.hpp"

// Clients ignore the progress in the message and play a lerp from its start. What is left of a linear lerp is itself a
// linear lerp, so that is sent instead.

namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

static constexpr int LERP_LINEAR = 1;

void FixVisualTransformLerpProgress() __attribute__((constructor));
void FixVisualTransformLerpProgress()
{
    if (!Config::Get<bool>("FIX_VISUAL_TRANSFORM_LERP_PROGRESS", true))
        return;

    LOG_INFO("Clients join a linear visual transform lerp where it is instead of at its start.");

    static Hooks::Hook s_WriteHook = Hooks::HookFunction(Functions::_ZN25ObjectVisualTransformData5WriteEP10CNWSPlayerP10CNWMessageRKS_,
        (void*)+[](CNWSPlayer *pPlayer, CNWMessage *pMessage, ObjectVisualTransformData *pData) -> void
        {
            // A pointer, as CallOriginal() would copy a reference and copying a lerp restarts it.
            struct Original { LerpFloat *pLerp; float fFrom; float fDuration; LerpFloat::TimeType start; LerpFloat::TimeType end; };
            static std::vector<Original> s_originals;
            s_originals.clear();

            for (auto &scope : pData->m_scopes)
            {
                auto &t = scope.second;
                for (auto *pLerp : { &t.m_scale.x, &t.m_scale.y, &t.m_scale.z, &t.m_rotate.x, &t.m_rotate.y, &t.m_rotate.z,
                                     &t.m_translate.x, &t.m_translate.y, &t.m_translate.z, &t.m_animationSpeed })
                {
                    // A repeating lerp would repeat only the part that is left.
                    if (pLerp->m_lerp_type != LERP_LINEAR || pLerp->m_behavior_flags || pLerp->m_repeats_remaining ||
                        pLerp->m_value_from == pLerp->m_value_to)
                        continue;
                    const float fProgress = ((float(*)(const LerpFloat*))Functions::_ZNK9LerpFloat8ProgressEv)(pLerp);
                    if (fProgress <= 0.0f || fProgress >= 1.0f)
                        continue;
                    s_originals.push_back({ pLerp, pLerp->m_value_from, pLerp->m_lerp_duration, pLerp->m_lerp_start, pLerp->m_lerp_end });
                    pLerp->m_value_from += (pLerp->m_value_to - pLerp->m_value_from) * fProgress;
                    pLerp->m_lerp_duration *= 1.0f - fProgress;
                    pLerp->Refresh();
                }
            }

            s_WriteHook->CallOriginal<void>(pPlayer, pMessage, pData);

            for (auto &original : s_originals)
            {
                original.pLerp->m_value_from = original.fFrom;
                original.pLerp->m_lerp_duration = original.fDuration;
                original.pLerp->m_lerp_start = original.start;
                original.pLerp->m_lerp_end = original.end;
            }
        }, Hooks::Order::Early);
}

}
