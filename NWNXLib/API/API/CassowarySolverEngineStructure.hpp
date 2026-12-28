#pragma once
#include "nwn_api.hpp"

#include <cstdint>
#include <utility>
#include <vector>

#include "CExoString.hpp"
#include "SharedPtrEngineStructure.hpp"

struct CResGFF;
struct CResStruct;
struct CassowarySolverEngineStructureShared;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CassowarySolverEngineStructure)
#endif

struct CassowarySolverEngineStructure : SharedPtrEngineStructure<CassowarySolverEngineStructureShared>
{
    CassowarySolverEngineStructure();
    virtual ~CassowarySolverEngineStructure() {}
    static uint64_t* GetNextIdPtr();
    uint64_t GetId() const override;
    bool IsEmpty() const override;
    void Clear() override;
    void Unlink() override;
    CExoString GetDebugString() const;
    std::vector<std::pair<CExoString, float>> GetDebugVariables() const;
    void SaveToGFF(CResGFF* g, CResStruct* s) override;
    void LoadFromGff(CResGFF* g, CResStruct* s) override;

#ifdef NWN_CLASS_EXTENSION_CassowarySolverEngineStructure
    NWN_CLASS_EXTENSION_CassowarySolverEngineStructure
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CassowarySolverEngineStructure)
#endif
