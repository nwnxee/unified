#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(JsonEngineStructureShared)
#endif

struct JsonEngineStructureShared
{
    const uint64_t m_id;
    json m_json;
    CExoString m_error;

#ifdef NWN_CLASS_EXTENSION_JsonEngineStructureShared
    NWN_CLASS_EXTENSION_JsonEngineStructureShared
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(JsonEngineStructureShared)
#endif
