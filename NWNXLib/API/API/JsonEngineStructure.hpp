#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <set>

#include "CExoString.hpp"
#include "SharedPtrEngineStructure.hpp"

struct CResGFF;
struct CResStruct;
struct JsonEngineStructureShared;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(JsonEngineStructure)
#endif

struct JsonEngineStructure : SharedPtrEngineStructure<JsonEngineStructureShared>
{
    enum Type
    {
        TYPE_NULL = 0,
        TYPE_OBJECT = 1,
        TYPE_ARRAY = 2,
        TYPE_STRING = 3,
        TYPE_INTEGER = 4,
        TYPE_FLOAT = 5,
        TYPE_BOOL = 6
    };

    enum ArrayTransformType
    {
        SORT_ASCENDING = 1,
        SORT_DESCENDING = 2,
        SHUFFLE = 3,
        REVERSE = 4,
        UNIQUE = 5,
        COALESCE = 6
    };

    enum FindConditional
    {
        EQUALS = 0,
        LT = 1,
        LTE = 2,
        GT = 3,
        GTE = 4
    };

    enum SetOperation
    {
        SET_SUBSET = 1,
        SET_UNION = 2,
        SET_INTERSECT = 3,
        SET_DIFFERENCE = 4,
        SET_SYMMETRIC_DIFFERENCE = 5
    };

    virtual ~JsonEngineStructure() {}
    static uint64_t* GetNextIdPtr();
    uint64_t GetId() const override;
    bool IsEmpty() const override;
    void Clear() override;
    void Unlink() override;
    const json& Get() const;
    json& Access();
    CExoString& AccessError();
    JsonEngineStructure();
    JsonEngineStructure(const json& j, const CExoString& err = "");
    JsonEngineStructure(json&& j, CExoString&& err);
    JsonEngineStructure* VMDeepCopy() const;
    void SaveToGFF(CResGFF* g, CResStruct* s) override;
    void LoadFromGff(CResGFF* g, CResStruct* s) override;
    CExoString GetError() const;

#ifdef NWN_CLASS_EXTENSION_JsonEngineStructure
    NWN_CLASS_EXTENSION_JsonEngineStructure
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(JsonEngineStructure)
#endif
