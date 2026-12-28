#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <vector>

namespace NWSQLite {
namespace Migrations {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(NWSQLite_Migrations_Definition)
#endif

struct Definition
{
    struct MigrationDef
    {
        const char* m_label;
        const char* m_sql;
    };

    int64_t m_user_version = 0;
    const char* m_schema = nullptr;
    std::vector<MigrationDef> m_migrations;

    Definition() {}
    Definition(int64_t user_version, const char* schema, std::vector<MigrationDef> migrations) : m_user_version(user_version), m_schema(schema), m_migrations(migrations) {}

#ifdef NWN_CLASS_EXTENSION_NWSQLite_Migrations_Definition
    NWN_CLASS_EXTENSION_NWSQLite_Migrations_Definition
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(NWSQLite_Migrations_Definition)
#endif

}
}
