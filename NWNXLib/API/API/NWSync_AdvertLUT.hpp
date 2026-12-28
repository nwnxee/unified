#pragma once
#include "nwn_api.hpp"

#include <unordered_map>
#include <vector>

#include "CExoString.hpp"
#include "CUUID.hpp"
#include "NWSync_Advertisement.hpp"

struct CResGFF;
struct CResStruct;

namespace NWSync {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSync_AdvertLUT)
#endif

struct AdvertLUT
{
    struct Entry
    {
        CUUID m_uuid;
        NWSync::Advertisement m_nwsync;
    };

    using Map = std::unordered_map<CExoString, std::vector<Entry>>;

    Map m_lut;

    const Entry* FindPlayableForModuleName(const CExoString& moduleName) const;
    bool LoadFromGff(CResGFF * pRes, CResStruct * pStruct, const char* structLabel);
    void SaveToGff(CResGFF * pRes, CResStruct * pStruct, const char* structLabel) const;

#ifdef NWN_CLASS_EXTENSION_NWSync_AdvertLUT
    NWN_CLASS_EXTENSION_NWSync_AdvertLUT
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSync_AdvertLUT)
#endif

}
