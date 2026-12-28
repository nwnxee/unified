#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>

#include "CExoString.hpp"
#include "InstanceLookup_List.hpp"
#include "NWSync_CNWSync.hpp"
#include "NWSync_NWSYNC_STATE_DISCOVERY.hpp"

namespace Hash {
    struct SHA1;
}

namespace NWSync {
    struct CNWCSyncInternal;
}

namespace NWSync {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSync_CNWCSync)
#endif

struct CNWCSync : InstanceLookup::List<CNWCSync>
{
    struct Progress
    {
        int m_currentState;
        CExoString m_currentStateMessage;
        int m_currentStatePercentage;
        size_t m_currentFile;
        size_t m_totalFiles;
        CExoString m_currentTransferMessage;
        size_t m_averageNetworkBps;
        size_t m_averageDiskBps;
        uint64_t m_allFilesBytesTransferred;
        uint64_t m_allFilesBytesTotal;
        uint64_t m_manifestFilesBytesTotal;
        size_t m_manifestFiles;
        uint64_t m_manifestFilesBytesSkip;
        size_t m_manifestFilesSkip;
        size_t m_manifestParseProgress;
        bool m_manifestMetadataReceived;
        CNWSync::ManifestMetaData m_manifestMetaData;

        Progress() : m_currentState(NWSYNC_STATE_DISCOVERY), m_currentStatePercentage(0), m_currentFile(0), m_totalFiles(0), m_averageNetworkBps(0), m_averageDiskBps(0), m_allFilesBytesTransferred(0), m_allFilesBytesTotal(0), m_manifestFilesBytesTotal(0), m_manifestFiles(0), m_manifestFilesBytesSkip(0), m_manifestFilesSkip(0), m_manifestParseProgress(0), m_manifestMetadataReceived(false) {}
    };

    CNWCSyncInternal* m_internal;

    CNWCSync(const CExoString& manifestUrl, const Hash::SHA1& manifestHash, const CExoString& serverAddress, const CExoString& serverKxpk);
    ~CNWCSync();
    bool Update() noexcept;
    const Progress& GetStatus() const;
    void SetSyncPermission(bool allow);
    void Cancel(const CExoString& errMsg = "Aborted.");

#ifdef NWN_CLASS_EXTENSION_NWSync_CNWCSync
    NWN_CLASS_EXTENSION_NWSync_CNWCSync
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSync_CNWCSync)
#endif

}
