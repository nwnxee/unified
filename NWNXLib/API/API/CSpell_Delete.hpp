#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CSpell_Delete)
#endif

struct CSpell_Delete
{
    uint8_t m_nSpellLevel;
    uint8_t m_nSpellSlot;

#ifdef NWN_CLASS_EXTENSION_CSpell_Delete
    NWN_CLASS_EXTENSION_CSpell_Delete
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CSpell_Delete)
#endif
