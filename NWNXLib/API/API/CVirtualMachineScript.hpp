#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

#include "CExoString.hpp"
#include "CVirtualMachineStack.hpp"
#include "DataBlockRef.hpp"

struct DataBlock;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CVirtualMachineScript)
#endif

struct CVirtualMachineScript
{
    struct JmpData
    {
        struct Target
        {
            int32_t nVMInstPtr;
            int32_t nInstPtr;
            int32_t nStackPtr;
            int32_t nInstPtrLevel;
        };

        bool bFromLongJmp;
        int32_t nRetVal;
        Target cTarget;
    };

    using JmpLabel = std::string;
    using JmpDataMap = std::unordered_map<JmpLabel, JmpData>;

    CVirtualMachineStack * m_pStack;
    int32_t m_nStackSize;
    int32_t m_nInstructPtr;
    int32_t m_nSecondaryInstructPtr;
    CExoString m_sScriptName;
    DataBlockRef m_pCode;
    DataBlockRef m_pNDB;
    int32_t m_nScriptEventID;
    JmpDataMap m_cLongJmpData;
    CExoString m_sScriptChunk;

    CVirtualMachineScript()
    {
        m_sScriptName = "";
        m_pStack = nullptr;
        m_nStackSize = 0;
        m_nInstructPtr = 0;
        m_nSecondaryInstructPtr = 0;
        m_pCode = nullptr;
        m_nScriptEventID = 0;
        m_sScriptChunk = "";
    }
    ~CVirtualMachineScript()
    {
        delete m_pStack;
        m_pStack = nullptr;
    }

#ifdef NWN_CLASS_EXTENSION_CVirtualMachineScript
    NWN_CLASS_EXTENSION_CVirtualMachineScript
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CVirtualMachineScript)
#endif
