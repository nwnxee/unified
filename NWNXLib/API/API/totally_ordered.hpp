#pragma once
#include "nwn_api.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(totally_ordered)
#endif

template<typename T>
struct totally_ordered
{
#ifdef NWN_CLASS_EXTENSION_totally_ordered
    NWN_CLASS_EXTENSION_totally_ordered
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(totally_ordered)
#endif
