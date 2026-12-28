#pragma once
#include "nwn_api.hpp"

#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Quaternion)
#endif

struct Quaternion
{
    float w;
    float x;
    float y;
    float z;

    Quaternion() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
    Quaternion(Vector v, float t)
    {
        t *= 0.5f;  v.Normalize(); w = cosf(t); v *= sinf(t); x = v.x; y = v.y; z = v.z;
    }
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
    Quaternion& operator*=(float s);

#ifdef NWN_CLASS_EXTENSION_Quaternion
    NWN_CLASS_EXTENSION_Quaternion
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Quaternion)
#endif
