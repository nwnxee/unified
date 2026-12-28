#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "StackElement.hpp"

struct CResGFF;
struct CResStruct;
struct CVirtualMachine;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CVirtualMachineStack)
#endif

struct CVirtualMachineStack
{
    int32_t m_nStackPointer;
    int32_t m_nBasePointer;
    int32_t m_nTotalSize;
    StackElement* m_pStackNodes;
    CVirtualMachine * m_pVMachine;

    CVirtualMachineStack();
    ~CVirtualMachineStack();
    void InitializeStack();
    void ModifyIntegerAtLocation(int32_t nSourceLocation, int32_t nDelta);
    void AssignLocationToLocation(int32_t nSourceLocation, int32_t nDestLocation);
    void AddToTopOfStack(int32_t nAuxCode);
    void CopyFromStack(CVirtualMachineStack * pStack, int32_t nStackSizeToSave, int32_t nBaseStackSizeToSave);
    BOOL SaveStack(CResGFF * pRes, CResStruct * pStruct);
    BOOL LoadStack(CResGFF * pRes, CResStruct * pStruct);
    void ClearStack();
    void SetVirtualMachine(CVirtualMachine * pVMachine)
    {
        m_pVMachine = pVMachine;
    }
    int32_t GetBasePointer()
    {
        return m_nBasePointer;
    }
    void SetBasePointer(int32_t nSize)
    {
        m_nBasePointer = nSize;
    }
    int32_t GetStackPointer()
    {
        return m_nStackPointer;
    }
    void SetStackPointer(int32_t nSize);
    StackElement& GetStackNode(int32_t index)
    {
        return m_pStackNodes[index];
    }
    uint8_t GetStackNodeType(int32_t index)
    {
        return GetStackNode(index).m_nType;
    }
    void SetStackNodeType(int32_t index, uint8_t type)
    {
        GetStackNode(index).m_nType = type;
    }

#ifdef NWN_CLASS_EXTENSION_CVirtualMachineStack
    NWN_CLASS_EXTENSION_CVirtualMachineStack
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CVirtualMachineStack)
#endif
