#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "Nui_JSON_ElementId.hpp"
#include "Nui_JSON_EventPayload.hpp"
#include "Nui_JSON_EventType.hpp"
#include "Nui_JSON_WindowToken.hpp"
#include "OBJECT_ID.hpp"

namespace Nui {
namespace JSON {

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Nui_JSON_Event)
#endif

struct Event
{
    OBJECT_ID m_player = 0x7f000000;
    WindowToken m_token = 0;
    EventType m_event;
    ElementId m_element;
    int32_t m_array_index = -1;
    EventPayload m_payload = {};

#ifdef NWN_CLASS_EXTENSION_Nui_JSON_Event
    NWN_CLASS_EXTENSION_Nui_JSON_Event
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Nui_JSON_Event)
#endif

}
}
