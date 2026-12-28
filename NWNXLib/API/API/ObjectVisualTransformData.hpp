#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <map>

#include "CAurObjectVisualTransformData.hpp"

struct CNWCMessage;
struct CNWMessage;
struct CNWSPlayer;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(ObjectVisualTransformData)
#endif

struct ObjectVisualTransformData
{
    typedef int32_t ScopeIndex;
    typedef std::map<ScopeIndex, CAurObjectVisualTransformData> ScopesStorage;

    ScopesStorage m_scopes;

    static const ObjectVisualTransformData s_IdentityVisualTransformData;

    ObjectVisualTransformData() {}
    static void Write(CNWSPlayer*, CNWMessage*, const ObjectVisualTransformData&);
    static ObjectVisualTransformData Read(CNWCMessage*);
    bool Clear()
    {
        bool ret = !m_scopes.empty();
        m_scopes.clear();
        return ret;
    }

#ifdef NWN_CLASS_EXTENSION_ObjectVisualTransformData
    NWN_CLASS_EXTENSION_ObjectVisualTransformData
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(ObjectVisualTransformData)
#endif
