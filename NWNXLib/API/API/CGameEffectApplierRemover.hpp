#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"

struct CGameEffect;
struct CNWSObject;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CGameEffectApplierRemover)
#endif

struct CGameEffectApplierRemover
{
    CGameEffectApplierRemover() {}
    virtual ~CGameEffectApplierRemover() {}
    virtual void InitializeEffects() = 0;
    virtual int32_t OnEffectApplied(CNWSObject * object, CGameEffect * effect, BOOL bLoadingGame = false) = 0;
    virtual int32_t OnEffectRemoved(CNWSObject * object, CGameEffect * effect) = 0;

#ifdef NWN_CLASS_EXTENSION_CGameEffectApplierRemover
    NWN_CLASS_EXTENSION_CGameEffectApplierRemover
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CGameEffectApplierRemover)
#endif
