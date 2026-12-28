#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "Nui_JSON_BindName.hpp"
#include "Nui_JSON_BindValue.hpp"
#include "Nui_JSON_WindowToken.hpp"
#include "OBJECT_ID.hpp"

namespace Nui {
namespace JSON {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Nui_JSON_BindUpdate)
#endif

struct BindUpdate
{
    OBJECT_ID m_player = 0x7f000000;
    WindowToken m_token = 0;
    BindName m_bind;
    BindValue m_value;
    int32_t m_array_index = -1;

#ifdef NWN_CLASS_EXTENSION_Nui_JSON_BindUpdate
    NWN_CLASS_EXTENSION_Nui_JSON_BindUpdate
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Nui_JSON_BindUpdate)
#endif

}
}
