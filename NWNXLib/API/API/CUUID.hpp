#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CUUID)
#endif

struct CUUID
{
    uint64_t ab;
    uint64_t cd;

    CUUID() : ab(0), cd(0) {}
    bool empty() const
    {
        return ab == 0 && cd == 0;
    }
    operator bool() const
    {
        return !empty();
    }
    void clear()
    {
        ab = 0; cd = 0;
    }
    bool operator==(const CUUID & other) const
    {
        return ab == other.ab && cd == other.cd;
    }
    bool operator!=(const CUUID & other) const
    {
        return !operator==(other);
    }
    bool operator<(const CUUID & other) const
    {
        if( ab < other.ab ) return true;
        if( ab > other.ab ) return false;
        if( cd < other.cd ) return true;
        return false;
    }
    std::string pretty() const;
    std::string base62() const;
    std::string str() const;
    static CUUID uuid0();
    static CUUID uuid1();
    static CUUID uuid4();
    static CUUID rebuild(uint64_t ab, uint64_t cd);
    static CUUID rebuild(const std::string & uustr);

#ifdef NWN_CLASS_EXTENSION_CUUID
    NWN_CLASS_EXTENSION_CUUID
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CUUID)
#endif

namespace std {
    template<>
    struct hash<CUUID>
    {
        size_t operator()(const CUUID & uuid) const
        {
            if( sizeof(size_t) > 4 ) {
                return size_t( uuid.ab ^ uuid.cd );
            } else {
                uint64_t hash64 = uuid.ab ^ uuid.cd;
                return size_t( uint32_t( hash64 >> 32 ) ^ uint32_t( hash64 ) );
            }
        }
    };
}
