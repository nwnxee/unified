#pragma once
#include "nwn_api.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "CExoString.hpp"
#include "CUUID.hpp"
#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "Hash_SHA1.hpp"
#include "RESTYPE.hpp"
#include "Support.hpp"
#include "Task_CExoTaskRef.hpp"

struct DataBlock;
struct DataView;
struct json_t;

namespace NWSync {
    struct Advertisement;
    struct CNWSyncInternal;
}

namespace NWSync {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSync_CNWSync)
#endif

struct CNWSync
{
    struct ManifestMetaData
    {
        Hash::SHA1 m_sha1;
        uint32_t m_hashTreeDepth;
        CExoString m_moduleName;
        CExoString m_description;
        CUUID m_uuid;
        uint32_t m_groupId;
        bool m_includesModuleContents;
        bool m_includesClientContents;
        uint32_t m_totalBytes;
        uint32_t m_totalFiles;
        uint32_t m_createdAt;

        static CExoString ParseJson(json_t* obj, ManifestMetaData& out);
        static CExoString ParseJson(const char* fromJson, size_t jsonSize, ManifestMetaData& out);
    };

    struct ManifestInfo
    {
        Hash::SHA1 m_sha1;
        CExoString m_originUrl;
        uint32_t m_createdAt;
        uint32_t m_lastUsedAt;
        bool m_pinned;
        uint64_t m_mappingCount;
        ManifestMetaData m_metadata;
    };

    struct ManifestEntry
    {
        Hash::SHA1 m_sha1;
        CExoString m_resref;
        RESTYPE m_restype;
        int m_size;
    };

    struct Stats
    {
        uint64_t m_diskbytes = 0;

        explicit Stats() {}
    };

    struct ResRefBatchInsertEntry
    {
        Hash::SHA1 m_resrefSha1;
        DataBlockRef m_data;
        RESTYPE m_resType;

        ResRefBatchInsertEntry() : m_resType(0xFFFF) {}
        ResRefBatchInsertEntry(const Hash::SHA1& sha1, DataBlockRef buf, RESTYPE resType) : m_resrefSha1(sha1), m_data(buf), m_resType(0xFFFF) {}
    };

    struct MappingBatchInsertEntry
    {
        Hash::SHA1 m_resrefSha1;
        CExoString m_resRef;
        RESTYPE m_resType;
    };

    struct AsyncHousekeepingStatus
    {
        enum class Status
        {
            IN_PROGRESS,
            SUCCESS
        };

        Status m_status;
        CExoString m_humanReadable;
        int m_percentage;
    };

    using ResRefBatchInsertEntryAsyncResult = std::string;

    CNWSyncInternal* m_internal;
    std::atomic<bool> m_ready = false;
    std::unique_ptr<std::thread> m_init_thread;

    CNWSync(const CNWSync&) = delete;
    CNWSync(CNWSync&&) = delete;
    CNWSync& operator=(const CNWSync&) = delete;
    CNWSync& operator=(CNWSync&&) = delete;
    explicit CNWSync() noexcept;
    ~CNWSync();
    bool HasAdvertisedData(const Advertisement&) const noexcept;
    bool HasManifest(const Hash::SHA1& manifestSha1) const noexcept;
    bool HasResRef(const Hash::SHA1& resrefSha1) const noexcept;
    std::vector<CNWSync::ManifestEntry> GetManifestContents(const Hash::SHA1& manifestSha1) const noexcept;
    const DataBlockRef GetResrefData(const Hash::SHA1& resrefSha1) const noexcept;
    const DataBlockRef GetResrefData(const Hash::SHA1& manifestSha1, const CExoString& resRef, RESTYPE resType) const noexcept;
    ManifestInfo GetManifest(const Hash::SHA1& manifestSha1) const noexcept;
    std::vector<CNWSync::ManifestInfo> GetMatchingManifests(bool withoutModuleData, bool withModuleData, const Hash::SHA1& manifestSha1 = {}, const CUUID& matchingUUID = {}, size_t maxCount = 0) const noexcept;
    const DataBlockRef GetCachedManifest(const Hash::SHA1& manifestSha1) const noexcept;
    Stats GetStats() const noexcept;
    void MarkManifestUsedBy(const Hash::SHA1& manifestSha1, const CExoString& humanReadableDescriptor);
    void BatchInsertResRefData(const std::vector<ResRefBatchInsertEntry>& entries);
    Task::CExoTaskRef<ResRefBatchInsertEntryAsyncResult> BatchInsertResRefDataAsync(const std::vector<ResRefBatchInsertEntry>& entries);
    void CreateManifest(const Hash::SHA1& manifestSha1, const CExoString& originUrl, const std::vector<MappingBatchInsertEntry>& mappings);
    void SetManifestPinned(const Hash::SHA1& manifestSha1, bool pinned);
    void DeleteManifest(const Hash::SHA1& manifestSha1);
    void UpdateManifestMetaData(const Hash::SHA1& manifestSha1, const ManifestMetaData& data);
    void SetCachedManifest(const Hash::SHA1& manifestSha1, const DataViewRef& inData);
    AsyncHousekeepingStatus AsyncHousekeeping(bool startNewIfNotRunning);
    void AsyncHousekeepingJoin();
    void EnsureReady() const;

#ifdef NWN_CLASS_EXTENSION_NWSync_CNWSync
    NWN_CLASS_EXTENSION_NWSync_CNWSync
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSync_CNWSync)
#endif

}
