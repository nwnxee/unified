#include "nwnx.hpp"

#include "API/CAppManager.hpp"
#include "API/CNWMessage.hpp"

#include <chrono>
#include <cstring>

namespace Tweaks {

using namespace NWNXLib;
using namespace NWNXLib::API;

static constexpr int LogBurst = 10;
static std::chrono::steady_clock::time_point s_logWindowStart;
static int s_logged = 0;

// Whether the 32-bit length-prefixed string at the read position ends inside the message. The engine adds the length to
// the read position in 32 bits, so a length near 4 GB wraps, passes its check and is copied.
static bool StringFits(const CNWMessage *pMessage)
{
    const uint64_t pos = pMessage->m_nReadBufferPtr, size = pMessage->m_nReadBufferSize;
    if (!pMessage->m_pnReadBuffer || pos + 4 > size)
        return true; // the engine reads the length as 0

    uint32_t length;
    std::memcpy(&length, pMessage->m_pnReadBuffer + pos, sizeof(length));
    if (length == 0xFFFFFFFF) // the engine takes strlen() of what follows
        return std::memchr(pMessage->m_pnReadBuffer + pos + 4, 0, size - pos - 4) != nullptr;

    return pos + 4 + length <= size;
}

void FixMessageStringLength() __attribute__((constructor));
void FixMessageStringLength()
{
    if (!Config::Get<bool>("FIX_MESSAGE_STRING_LENGTH", false))
        return;

    LOG_INFO("A string in a client message that runs past the end of the message will be read as empty.");

    static Hooks::Hook s_ReadCExoStringHook = Hooks::HookFunction(&CNWMessage::ReadCExoString,
        +[](CNWMessage *pMessage, int32_t nCount) -> CExoString
        {
            // Shorter lengths can't wrap; type markers only exist when multiplayer is off.
            if (nCount != 32 || !Globals::AppManager()->m_bMultiplayerEnabled || StringFits(pMessage))
                return s_ReadCExoStringHook->CallOriginal<CExoString>(pMessage, nCount);

            const auto now = std::chrono::steady_clock::now();
            if (now - s_logWindowStart >= std::chrono::minutes(1))
            {
                s_logWindowStart = now;
                s_logged = 0;
            }
            if (s_logged++ < LogBurst)
                LOG_WARNING("Read an overlong string in a message from player id 0x%08x as empty.", pMessage->m_dwPlayerID);

            // Past the end, as the engine leaves it for a string that doesn't fit, so later reads give 0.
            pMessage->m_nReadBufferPtr = pMessage->m_nReadBufferSize + 1;
            return CExoString("");
        }, Hooks::Order::Final);
}

}
