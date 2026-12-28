#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>

#include "CExoString.hpp"
#include "DataBlockRef.hpp"
#include "DataViewRef.hpp"
#include "JsonEngineStructure.hpp"
#include "NWCompressedBuffer_CompressedBufferHandler.hpp"
#include "NWSQLite_Database.hpp"
#include "RESTYPE.hpp"

struct CScriptLocation;
struct DataBlock;
struct DataView;
struct Vector;

namespace sqlite {
    struct database;
}

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CCampaignDB)
#endif

struct CCampaignDB
{
    std::unordered_map<std::string, std::shared_ptr<NWSQLite::Database>> m_open_dbs;
    class NWCompressedBuffer::CompressedBufferHandler m_cbh;

    CCampaignDB();
    virtual ~CCampaignDB();
    float GetFloat(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, float fOtherwise = 0.0f);
    int32_t GetInt(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, int32_t nOtherwise = 0);
    Vector* GetVector(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId);
    CScriptLocation* GetLocation(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId);
    CExoString GetString(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const CExoString& sOtherwise = "");
    JsonEngineStructure GetJson(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId);
    DataBlockRef GetBinaryData(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId);
    bool SetFloat(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const float flData);
    bool SetInt(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const int32_t nData);
    bool SetVector(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const Vector & vData);
    bool SetLocation(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const CScriptLocation & locData);
    bool SetString(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const CExoString & sData);
    bool SetJson(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const JsonEngineStructure& data);
    bool SetBinaryData(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId, const DataViewRef& data, const RESTYPE restypeHint);
    bool DeleteVar(const CExoString & sDatabase, const CExoString & sVarName, const CExoString & sPlayerId);
    bool DestroyDatabase(const CExoString & sDatabase);
    std::shared_ptr<NWSQLite::Database> GetDatabaseForUserAccess(const CExoString& sDatabase)
    {
        return GetDatabaseFor(sDatabase, true);
    }
    bool HasEntry(const CExoString & sDatabase, char nVarType, const CExoString & sVarName, const CExoString & sPlayerId);
    std::unique_ptr<NWSQLite::Database> OpenDatabase(const CExoString& sDatabase, bool tableAuthorizer);
    std::shared_ptr<NWSQLite::Database> GetDatabaseFor(const CExoString& sDatabase, bool tableAuthorizer);
    void MigrateLegacyRecords();
    template<typename T>
    T WithDB(const CExoString& sDatabase, const T otherwise, std::function<T(sqlite::database&)> call)
    {
        try
        {
            return call(*GetDatabaseFor(sDatabase, false));
        }
        catch (std::exception& err)
        {
            HandleError(err);
            return otherwise;
        }
    }
    void HandleError(std::exception& err);
    std::tuple<bool, DataBlockRef> Compress(const DataViewRef& in, RESTYPE advisoryResType, const CExoString& debugOrigin);
    DataBlockRef Decompress(const DataViewRef& in, bool compressed, const CExoString& debugOrigin);

#ifdef NWN_CLASS_EXTENSION_CCampaignDB
    NWN_CLASS_EXTENSION_CCampaignDB
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CCampaignDB)
#endif
