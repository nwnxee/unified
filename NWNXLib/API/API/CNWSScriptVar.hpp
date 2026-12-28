#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoString.hpp"
#include "CScriptLocation.hpp"
#include "CassowarySolverEngineStructure.hpp"
#include "JsonEngineStructure.hpp"
#include "OBJECT_ID.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSScriptVar)
#endif

struct CNWSScriptVar
{
    int32_t m_int;
    float m_float;
    OBJECT_ID m_objectId;
    CExoString m_string;
    CScriptLocation m_location;
    CassowarySolverEngineStructure m_cswy;
    JsonEngineStructure m_json;

    explicit CNWSScriptVar();
    CNWSScriptVar(const CNWSScriptVar&);
    CNWSScriptVar& operator=(const CNWSScriptVar&);
    CNWSScriptVar(CNWSScriptVar&&) = delete;
    CNWSScriptVar& operator=(CNWSScriptVar&&) = delete;
    bool HasInt() const
    {
        return m_int != 0;
    }
    bool HasFloat() const
    {
        return m_float != 0.0f;
    }
    bool HasObject() const
    {
        return m_objectId != 0x7f000000;
    }
    bool HasString() const
    {
        return !m_string.IsEmpty();
    }
    bool HasLocation() const
    {
        return !m_location.IsEmpty();
    }
    bool HasCswy() const
    {
        return !m_cswy.IsEmpty();
    }
    bool HasJson() const
    {
        return !m_json.IsEmpty();
    }
    bool IsEmpty() const
    {
        return !HasInt() &&
               !HasFloat() &&
               !HasObject() &&
               !HasString() &&
               !HasLocation() &&
               !HasCswy() &&
               !HasJson();
    }
    void Reset(uint32_t nVarType);

#ifdef NWN_CLASS_EXTENSION_CNWSScriptVar
    NWN_CLASS_EXTENSION_CNWSScriptVar
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSScriptVar)
#endif
