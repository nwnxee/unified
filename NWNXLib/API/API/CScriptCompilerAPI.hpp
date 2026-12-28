#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "BOOL.hpp"
#include "RESTYPE.hpp"
#include "STRREF.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CScriptCompilerAPI)
#endif

struct CScriptCompilerAPI
{
    BOOL (*ResManUpdateResourceDirectory)(const char* sAlias);
    int32_t (*ResManWriteToFile)(const char* sFileName, RESTYPE nResType, const uint8_t* pData, size_t nSize, bool bBinary);
    const char* (*ResManLoadScriptSourceFile)(const char* sFileName, RESTYPE nResType);
    const char* (*TlkResolve)(STRREF strRef);

    CScriptCompilerAPI()
    {
        memset(this, 0, sizeof(CScriptCompilerAPI));
    }

#ifdef NWN_CLASS_EXTENSION_CScriptCompilerAPI
    NWN_CLASS_EXTENSION_CScriptCompilerAPI
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CScriptCompilerAPI)
#endif
