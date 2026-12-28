#pragma once
#include "nwn_api.hpp"

#include "CExoString.hpp"
#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSAreaGrassOverride)
#endif

struct CNWSAreaGrassOverride
{
    CExoString sTexture;
    float fDensity = 0.0f;
    float fHeight = 0.0f;
    Vector vAmbient = {};
    Vector vDiffuse = {};

#ifdef NWN_CLASS_EXTENSION_CNWSAreaGrassOverride
    NWN_CLASS_EXTENSION_CNWSAreaGrassOverride
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSAreaGrassOverride)
#endif
