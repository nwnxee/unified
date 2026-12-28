#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

#include "CExoString.hpp"
#include "Hash_SHA1.hpp"

struct CExoFile;
struct CNWMessage;
struct CResGFF;
struct CResStruct;
struct json_t;

namespace NWSync {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSync_Advertisement)
#endif

struct Advertisement
{
    struct Manifest
    {
        Hash::SHA1 m_hash;
        uint8_t m_flags;
        uint8_t m_languageId;

        static constexpr uint8_t LOCSTRING_ANY = 255;
        static constexpr uint8_t FLAG_REQUIRED = 1;

        Manifest(const Hash::SHA1& hash, uint8_t flags = 1, uint8_t languageId = 255) : m_hash(hash), m_flags(flags), m_languageId(languageId) {}
        bool ShouldLoadOnClient() const;
    };

    Hash::SHA1 m_primary_manifest;
    std::vector<Manifest> m_additional_manifests;
    CExoString m_url;

    static CExoString ParseJson(json_t* obj, Advertisement& out);
    static CExoString ParseJson(const char* fromJson, size_t jsonSize, Advertisement& out);
    bool LoadFromGff(CResGFF * pRes, CResStruct * pStruct, const char* structLabel);
    void SaveToGff(CResGFF * pRes, CResStruct * pStruct, const char* structLabel) const;
    bool ReadFromNetwork(CNWMessage* msg);
    void WriteToNetwork(CNWMessage* msg) const;
    void WriteToFile(CExoFile& f) const;

#ifdef NWN_CLASS_EXTENSION_NWSync_Advertisement
    NWN_CLASS_EXTENSION_NWSync_Advertisement
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSync_Advertisement)
#endif

}
