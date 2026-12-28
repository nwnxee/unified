#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <memory>
#include <unordered_set>

#include "CExoString.hpp"
#include "SharedPtrEngineStructure.hpp"

struct CResGFF;
struct CResStruct;
struct SqlQueryEngineStructureShared;

namespace NWSQLite {
    struct Database;
}

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(SqlQueryEngineStructure)
#endif

struct SqlQueryEngineStructure : SharedPtrEngineStructure<SqlQueryEngineStructureShared>
{
    enum class State
    {
        EMPTY,
        NEW,
        ROW,
        DONE
    };

    using SeenDatabasesType = std::unordered_set<std::shared_ptr<NWSQLite::Database>>;

    SqlQueryEngineStructure();
    virtual ~SqlQueryEngineStructure() {}
    static uint64_t* GetNextIdPtr();
    uint64_t GetId() const override;
    bool IsEmpty() const override;
    void Clear() override;
    void Unlink() override;
    CExoString GetQuery() const;
    State GetState() const;
    int GetErrCode() const;
    CExoString GetErrStr() const;
    void Reset(bool bClearBinds);
    void SaveToGFF(CResGFF* g, CResStruct* s) override;
    void LoadFromGff(CResGFF* g, CResStruct* s) override;
    static SeenDatabasesType& GetDatabasesSeen();

#ifdef NWN_CLASS_EXTENSION_SqlQueryEngineStructure
    NWN_CLASS_EXTENSION_SqlQueryEngineStructure
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(SqlQueryEngineStructure)
#endif
