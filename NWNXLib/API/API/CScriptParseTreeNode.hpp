#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <cstdio>

#include "CExoString.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptParseTreeNode)
#endif

struct CScriptParseTreeNode
{
    int32_t nOperation;
    CExoString * m_psStringData;
    int32_t nIntegerData;
    int32_t nIntegerData2;
    int32_t nIntegerData3;
    int32_t nIntegerData4;
    float fFloatData;
    float fVectorData[3];
    int32_t m_nFileReference;
    int32_t nLine;
    int32_t nChar;
    CScriptParseTreeNode * pLeft;
    CScriptParseTreeNode * pRight;
    int32_t nType;
    CExoString * m_psTypeName;
    int32_t m_nStackPointer;
    bool m_bAllowAsDefaultValueInFunctionDecl;

    CScriptParseTreeNode()
    {
        m_psStringData = nullptr; m_psTypeName = nullptr; Clean();
    }
    void Clean()
    {
        if (m_psStringData != nullptr)
        {
            delete m_psStringData;
            m_psStringData = nullptr;
        }
        if (m_psTypeName != nullptr)
        {
            delete m_psTypeName;
            m_psTypeName = nullptr;
        }

        nOperation = 0;
        nIntegerData = 0;
        nIntegerData2 = 0;
        nIntegerData3 = 0;
        nIntegerData4 = 0;
        fFloatData = 0.0f;
        pLeft = nullptr ;
        pRight = nullptr;
        fVectorData[0] = 0.0f;
        fVectorData[1] = 0.0f;
        fVectorData[2] = 0.0f;
        m_nFileReference = -1;
        nLine = 0;
        nChar = 0;
        nType = 0;
        m_nStackPointer = 0;
        m_bAllowAsDefaultValueInFunctionDecl = true;
    }
    ~CScriptParseTreeNode()
    {
        if (m_psStringData != nullptr)
        {
            delete m_psStringData;
            m_psStringData = nullptr;
        }
        if (m_psTypeName != nullptr)
        {
            delete m_psTypeName;
            m_psTypeName = nullptr;
        }
    }

#ifdef NWN_CLASS_EXTENSION_CScriptParseTreeNode
    NWN_CLASS_EXTENSION_CScriptParseTreeNode
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptParseTreeNode)
#endif
