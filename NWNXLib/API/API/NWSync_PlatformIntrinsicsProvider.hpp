#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <stdexcept>

#include "NWSQLite_Migrations_Definition.hpp"

struct CExoString;

namespace NWSQLite {
    struct Database;
}

namespace NWSync {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSync_PlatformIntrinsicsProvider)
#endif

struct PlatformIntrinsicsProvider
{
    struct out_of_space_error : std::runtime_error
    {
        out_of_space_error() : runtime_error("We ran out of storage space") {}
    };

    struct StorageShard
    {
        using Identifier = uint32_t;
        using Serial = uint64_t;

        const Identifier m_id;
        const NWSQLite::Migrations::Definition m_migrations;
        std::unique_ptr<NWSQLite::Database> m_db;
        Serial m_serial;

        void PlatformCommit();
        explicit StorageShard(Identifier id, const NWSQLite::Migrations::Definition& migrations);
        virtual ~StorageShard();
        template<typename T>
        T GetMeta(const CExoString& key, T otherwise);
        template<typename T>
        void SetMeta(const CExoString& key, T value);
    };

    struct StorageShardAllocParams
    {
        StorageShard::Identifier m_id;
        NWSQLite::Migrations::Definition m_migrations;

        static constexpr uint32_t ANY = 4294967295;

        StorageShardAllocParams(StorageShard::Identifier request = 4294967295, const NWSQLite::Migrations::Definition& migrations = {}) : m_id(request), m_migrations(migrations) {}
        StorageShardAllocParams(const NWSQLite::Migrations::Definition& migrations) : m_id(ANY), m_migrations(migrations) {}
    };

    using StorageShardPtr = std::shared_ptr<StorageShard>;
    using StorageShardMap = std::map<StorageShard::Identifier, StorageShardPtr>;

    static std::map<StorageShard::Identifier, std::weak_ptr<StorageShard>> s_by_identifier;

    static StorageShardMap OpenAllAllocatedStorageShards(const StorageShardAllocParams& p);
    static StorageShardPtr OpenOrAllocateStorageShard(const StorageShardAllocParams& p);

#ifdef NWN_CLASS_EXTENSION_NWSync_PlatformIntrinsicsProvider
    NWN_CLASS_EXTENSION_NWSync_PlatformIntrinsicsProvider
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSync_PlatformIntrinsicsProvider)
#endif

}
