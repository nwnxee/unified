#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <functional>
#include <string>

#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "External/sqlite3/include/sqlite3.h"
#include "External/sqlite3/sqlite_modern_cpp/sqlite_modern_cpp.h"
#include "InstanceLookup_List.hpp"
#include "NWSQLite_Migrations_Definition.hpp"

struct CExoString;
struct DataBlock;
struct DataView;

namespace NWSQLite {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSQLite_Database)
#endif

struct Database : sqlite::database, InstanceLookup::List<Database>
{
    struct PageInfo
    {
        uint64_t m_pageSize;
        uint64_t m_pageCount;
        uint64_t m_freelistCount;
        uint64_t m_maxPageCount;
        uint64_t m_storageBytes;

        PageInfo() : m_pageSize(0), m_pageCount(0), m_freelistCount(0), m_maxPageCount(0), m_storageBytes(0) {}
    };

    using TableAccessAuthorizer = std::function<bool(const std::string& table, bool write_or_read)>;

    const std::string m_label;
    const std::string m_path;
    const bool m_writeable;
    bool m_delete_after_close;
    bool m_authorizer_enabled;
    TableAccessAuthorizer m_table_access_authorizer;
    bool m_transaction;

    static int s_trace_mask;

    Database(const Database& other) = delete;
    Database& operator=(const Database&) = delete;
    explicit Database(const std::string& identifier, const std::string& path, DataViewRef copyAtomically = nullptr, const Migrations::Definition& source = NWSQLite::Migrations::Definition());
    virtual ~Database();
    static void CopyAtomically(sqlite3* from, sqlite3* into);
    DataBlockRef Serialize();
    void Deserialize(DataViewRef from);
    void Destroy();
    PageInfo GetPageInfo();
    void Transaction(const std::function<void()>& cb);
    void Savepoint(const char* savepointName, const std::function<void()>& cb);
    bool HasMigrationApplied(const CExoString& label) noexcept;
    static int SqliteSafeAuthorizer(void* udp, int action_code, const char* param1, const char* param2, const char* db_name, const char* trigger_name);
    static void SetGlobalTraceStmt(bool enabled);
    static void SetGlobalTraceProfile(bool enabled);
    void SetLocalTrace(int mask);
    static int TraceHandler(unsigned int t, void* pthis, void* p, void* x);
    static std::string EncodePath(const std::string& path);
    static bool EnsurePathWriteable(const CExoString& path);
    void Setup();
    void Optimize();
    void RunMigrations(Migrations::Definition source);
    void ApplyMigrationTransactional(const CExoString& label, const CExoString& sql);
    void MarkMigrationApplied(const CExoString& label);

#ifdef NWN_CLASS_EXTENSION_NWSQLite_Database
    NWN_CLASS_EXTENSION_NWSQLite_Database
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSQLite_Database)
#endif

}
