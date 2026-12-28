#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "CScriptParseTreeNode.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptParseTreeNodeBlock)
#endif

struct CScriptParseTreeNodeBlock
{
    CScriptParseTreeNode m_pNodes[4096];
    CScriptParseTreeNodeBlock * m_pNextBlock;

    CScriptParseTreeNodeBlock()
    {
        m_pNextBlock = nullptr;
        CleanBlockEntries();
    }
    void CleanBlockEntries()
    {
        uint32_t nCount;
        for (nCount = 0; nCount < 4096; ++nCount)
        {
            m_pNodes[nCount].Clean();
        }
    }

#ifdef NWN_CLASS_EXTENSION_CScriptParseTreeNodeBlock
    NWN_CLASS_EXTENSION_CScriptParseTreeNodeBlock
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptParseTreeNodeBlock)
#endif
