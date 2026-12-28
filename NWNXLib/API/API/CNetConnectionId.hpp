#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "DistinctSimpleType.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNetConnectionId)
#endif

struct CNetConnectionId : DistinctSimpleType<uint32_t>
{
    static const CNetConnectionId INVALID;
    static const CNetConnectionId MASTERSERVER;
    static const CNetConnectionId BROADCAST;
    static const CNetConnectionId SINGLEPLAYER;

    CNetConnectionId() : DistinctSimpleType(INVALID) {}
    explicit CNetConnectionId(uint32_t id) : DistinctSimpleType(id) {}

#ifdef NWN_CLASS_EXTENSION_CNetConnectionId
    NWN_CLASS_EXTENSION_CNetConnectionId
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNetConnectionId)
#endif
