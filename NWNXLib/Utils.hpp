#pragma once

#include "API/CNWSMessage.hpp"

#include <cstdint>
#include <cstring>
#include <optional>
#include <string>


namespace NWNXLib::Utils {

// The peeks read the current message's byte section without moving its read position. Like the game's own readers
// they give 0 or an empty value for anything past the end of what the client sent, and never read beyond it.
inline bool MessageHasBytes(CNWSMessage *pMessage, int64_t offset, int64_t size)
{
    if (!pMessage || !pMessage->m_pnReadBuffer || offset < 0 || size < 0)
        return false;
    return int64_t(pMessage->m_nReadBufferPtr) + offset + size <= int64_t(pMessage->m_nReadBufferSize);
}

template <typename T>
inline T PeekMessage(CNWSMessage *pMessage, int32_t offset)
{
    static_assert(std::is_pod<T>::value);
    T value{};
    if (MessageHasBytes(pMessage, offset, sizeof(T)))
        std::memcpy(&value, pMessage->m_pnReadBuffer + pMessage->m_nReadBufferPtr + offset, sizeof(T));
    return value;
}

// A length-prefixed string, or nullopt if its length is negative or runs past the end of the message.
inline std::optional<std::string> PeekMessageString(CNWSMessage *pMessage, int32_t offset)
{
    if (!MessageHasBytes(pMessage, offset, sizeof(int32_t)))
        return std::nullopt;
    const auto length = PeekMessage<int32_t>(pMessage, offset);
    if (!MessageHasBytes(pMessage, int64_t(offset) + sizeof(int32_t), length))
        return std::nullopt;
    return std::string(reinterpret_cast<const char*>(pMessage->m_pnReadBuffer + pMessage->m_nReadBufferPtr + offset + sizeof(int32_t)), length);
}

template <>
inline std::string PeekMessage<std::string>(CNWSMessage *pMessage, int32_t offset)
{
    return PeekMessageString(pMessage, offset).value_or("");
}

template <>
inline CResRef PeekMessage<CResRef>(CNWSMessage *pMessage, int32_t offset)
{
    if (!MessageHasBytes(pMessage, offset, 16))
        return CResRef();

    std::string string(reinterpret_cast<const char*>(pMessage->m_pnReadBuffer + pMessage->m_nReadBufferPtr + offset), 16);
    return CResRef(string);
}

}
