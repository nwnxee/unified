#pragma once
#include "nwn_api.hpp"

#include <cassert>
#include <cstdint>
#include <memory>

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(SharedPtrEngineStructure)
#endif

template<typename Shared>
struct SharedPtrEngineStructure
{
    std::shared_ptr<Shared> m_shared;

    Shared* Get()
    {
        return m_shared.get();
    }
    virtual uint64_t GetId() const = 0;
    SharedPtrEngineStructure(SharedPtrEngineStructure&&) = delete;
    SharedPtrEngineStructure& operator=(SharedPtrEngineStructure&&) = delete;
    SharedPtrEngineStructure() {}
    virtual ~SharedPtrEngineStructure() {}
    SharedPtrEngineStructure(const SharedPtrEngineStructure& other)
    {
        m_shared = other.m_shared;
    }
    SharedPtrEngineStructure& operator=(const SharedPtrEngineStructure& other)
    {
        m_shared = other.m_shared;
        return *this;
    }
    virtual bool IsEmpty() const = 0;
    virtual void Clear() = 0;
    virtual void Unlink() = 0;
    virtual void SaveToGFF(CResGFF* g, CResStruct* s)
    {
        assert(!"Implement me please.");
        return;
    }
    virtual void LoadFromGff(CResGFF* g, CResStruct* s)
    {
        assert(!"Implement me please.");
        return;
    }

#ifdef NWN_CLASS_EXTENSION_SharedPtrEngineStructure
    NWN_CLASS_EXTENSION_SharedPtrEngineStructure
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(SharedPtrEngineStructure)
#endif
