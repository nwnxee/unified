#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <unordered_map>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "CNWSScriptVar.hpp"
#include "CScriptLocation.hpp"
#include "CassowarySolverEngineStructure.hpp"
#include "JsonEngineStructure.hpp"
#include "OBJECT_ID.hpp"

struct CNWSCreature;
struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSScriptVarTable)
#endif

struct CNWSScriptVarTable
{
    std::unordered_map<CExoString, CNWSScriptVar> m_vars;
    CNWSCreature* m_pCreature;

    static const uint32_t VARTYPE_INTEGER;
    static const uint32_t VARTYPE_FLOAT;
    static const uint32_t VARTYPE_STRING;
    static const uint32_t VARTYPE_OBJECT;
    static const uint32_t VARTYPE_LOCATION;
    static const uint32_t VARTYPE_CSWY;
    static const uint32_t VARTYPE_JSON;

    CNWSScriptVar * MatchIndex(CExoString& sVarName, uint32_t nVarType, BOOL bCreate);
    void DeleteIndex(CExoString& sVarName, uint32_t nVarType);
    CNWSScriptVarTable()
    {
        m_pCreature = nullptr;
    }
    CNWSScriptVarTable(const CNWSScriptVarTable& other)
    {
        m_pCreature = nullptr;
        *this = other;
    }
    CNWSScriptVarTable& operator=(const CNWSScriptVarTable& other)
    {
        m_vars = other.m_vars;
        return *this;
    }
    CNWSScriptVarTable(CNWSScriptVarTable&&) = delete;
    CNWSScriptVarTable& operator=(CNWSScriptVarTable&&) = delete;
    int32_t GetInt(CExoString& sVarName);
    float GetFloat(CExoString& sVarName);
    CExoString GetString(CExoString& sVarName);
    OBJECT_ID GetObject(CExoString& sVarName);
    CScriptLocation GetLocation(CExoString& sVarName);
    CassowarySolverEngineStructure GetCswy(CExoString& sVarName);
    JsonEngineStructure GetJson(CExoString& sVarName);
    void SetInt(CExoString& sVarName, int32_t nValue, BOOL bLoading = false);
    void SetFloat(CExoString& sVarName, float fValue);
    void SetString(CExoString& sVarName, CExoString& sValue);
    void SetObject(CExoString& sVarName, OBJECT_ID oValue);
    void SetLocation(CExoString& sVarName, CScriptLocation lValue);
    void SetCswy(CExoString& sVarName, CassowarySolverEngineStructure cSolver);
    void SetJson(CExoString& sVarName, JsonEngineStructure cJson);
    void DestroyInt(CExoString& sVarName);
    void DestroyFloat(CExoString& sVarName);
    void DestroyString(CExoString& sVarName);
    void DestroyObject(CExoString& sVarName);
    void DestroyLocation(CExoString& sVarName);
    void DestroyCswy(CExoString& sVarName);
    void DestroyJson(CExoString& sVarName);
    void LoadVarTable(CResGFF * pRes, CResStruct * pStruct);
    void SaveVarTable(CResGFF * pRes, CResStruct * pStruct);

#ifdef NWN_CLASS_EXTENSION_CNWSScriptVarTable
    NWN_CLASS_EXTENSION_CNWSScriptVarTable
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSScriptVarTable)
#endif
