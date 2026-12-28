#pragma once
#include "nwn_api.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <utility>

#include "CExoString.hpp"
#include "Support.hpp"

namespace Hash {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Hash_SHA1)
#endif

struct SHA1
{
    bool m_empty;
    uint8_t m_data[20];
    char m_hex[41];

    void Clear()
    {
        m_empty = true;
        memset(m_data, 0, BinaryLength());
        hydro_bin2hex(m_hex, BinaryLength() * 2 + 1, m_data, BinaryLength());
    }
    void _swap(SHA1&& other)
    {
        std::swap(other.m_empty, m_empty);
        std::swap(other.m_data, m_data);
        std::swap(other.m_hex, m_hex);
    }
    SHA1& operator=(const SHA1& other)
    {
        m_empty = other.m_empty;
        memcpy(m_data, other.m_data, sizeof(m_data));
        memcpy(m_hex, other.m_hex, sizeof(m_hex));
        return *this;
    }
    SHA1(const SHA1& other)
    {
        *this = other;
    }
    SHA1& operator=(SHA1&& other)
    {
        _swap(std::move(other));
        return *this;
    }
    SHA1(SHA1&& other)
    {
        _swap(std::move(other));
    }
    const char* Hex() const
    {
        if (m_empty)
        {
            return "";
        }

        return m_hex;
    }
    const uint8_t* Data() const
    {
        if (m_empty)
        {
        }

        return m_data;
    }
    bool IsEmpty() const
    {
        return m_empty;
    }
    size_t BinaryLength() const
    {
        return SHA1_DIGEST_SIZE;
    }
    size_t HexLength() const
    {
        return SHA1_DIGEST_SIZE * 2;
    }
    SHA1()
    {
        Clear();
    }
    explicit SHA1(const uint8_t * ptr)
    {
        Clear();

        for (size_t i = 0; i < SHA1_DIGEST_SIZE; i++)
        {
            if (ptr[i] != 0)
            {
                m_empty = false;
            }
        }

        if (m_empty)
        {
            return;
        }

        m_empty = false;
        memcpy(m_data, ptr, BinaryLength());
        hydro_bin2hex(m_hex, BinaryLength() * 2 + 1, ptr, BinaryLength());
    }
    explicit SHA1(const CExoString& hex)
    {
        Clear();

        if (hex.GetLength() == 0 || (strspn(hex.CStr(), "0") == BinaryLength() * 2))
        {
            return;
        }

        if (strspn(hex.CStr(), "0123456789abcdefABCDEF") != BinaryLength() * 2)
        {
            assert(!"Invalid hex passed in. Dropping.");
            return;
        }

        m_empty = false;
        hydro_hex2bin(m_data, BinaryLength(), hex.CStr(), BinaryLength() * 2, nullptr, nullptr);
        hydro_bin2hex(m_hex, BinaryLength() * 2 + 1, m_data, BinaryLength());
    }
    static SHA1 Hash(const uint8_t* data, size_t len)
    {
        uint8_t hv[SHA1_DIGEST_SIZE];
        sha1(hv, data, len);
        return SHA1(hv);
    }
    bool operator==(const SHA1& other) const
    {
        return other.m_empty == m_empty && !memcmp(other.m_data, m_data, BinaryLength());
    }
    bool operator!=(const SHA1& other) const
    {
        return !operator==(other);
    }
    bool operator<(const SHA1& other) const
    {
        assert(!m_empty && !other.m_empty);
        return strcmp(m_hex, other.m_hex) < 0;
    }

#ifdef NWN_CLASS_EXTENSION_Hash_SHA1
    NWN_CLASS_EXTENSION_Hash_SHA1
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Hash_SHA1)
#endif

}

namespace std {
    template<>
    struct hash<Hash::SHA1>
    {
        std::size_t operator()(Hash::SHA1 const& s) const noexcept
        {
            assert(!s.IsEmpty());
            return std::hash<std::string>{}(s.Hex());
        }
    };
}
