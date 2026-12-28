#pragma once
#include "nwn_api.hpp"

#include <cstring>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(MaterialShaderParam)
#endif

struct MaterialShaderParam
{
    enum Type
    {
        UNSET = 0,
        INTEGER = 1,
        VEC4 = 2
    };

    Type m_nType;
    char m_sMaterialName[17];
    char m_sParamName[65];
    int m_nValue;
    float m_fValue1;
    float m_fValue2;
    float m_fValue3;
    float m_fValue4;

    MaterialShaderParam()
    {
        m_nType = UNSET;
        memset(m_sMaterialName, 0, 16 + 1);
        memset(m_sParamName, 0, 64 + 1);
        m_nValue = 0;
        m_fValue1 = 0;
        m_fValue2 = 0;
        m_fValue3 = 0;
        m_fValue4 = 0;
    }

#ifdef NWN_CLASS_EXTENSION_MaterialShaderParam
    NWN_CLASS_EXTENSION_MaterialShaderParam
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(MaterialShaderParam)
#endif
