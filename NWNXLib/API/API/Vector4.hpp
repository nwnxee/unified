#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Vector4)
#endif

struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4() : x(0), y(0), z(0), w(0) {}
    Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    Vector4(const Vector& v, float _w = 0.0f) : x(v.x), y(v.y), z(v.z), w(_w) {}
    Vector4(const float * f) : x(f[0]), y(f[1]), z(f[2]), w(f[3]) {}
    void Normalize();

#ifdef NWN_CLASS_EXTENSION_Vector4
    NWN_CLASS_EXTENSION_Vector4
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Vector4)
#endif
