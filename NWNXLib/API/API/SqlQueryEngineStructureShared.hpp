#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <memory>

#include "CExoString.hpp"
#include "External/sqlite3/include/sqlite3.h"
#include "SqlQueryEngineStructure.hpp"

namespace NWSQLite {
    struct Database;
}

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(SqlQueryEngineStructureShared)
#endif

struct SqlQueryEngineStructureShared
{
    using State = SqlQueryEngineStructure::State;

    const uint64_t m_id;
    CExoString m_query;
    std::shared_ptr<NWSQLite::Database> m_db;
    sqlite3_stmt* m_stmt;
    int m_errcode;
    CExoString m_errstr;
    State m_state;

#ifdef NWN_CLASS_EXTENSION_SqlQueryEngineStructureShared
    NWN_CLASS_EXTENSION_SqlQueryEngineStructureShared
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(SqlQueryEngineStructureShared)
#endif
