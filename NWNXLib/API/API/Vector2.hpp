#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "Vector.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Vector2)
#endif

struct Vector2
{
    float x;
    float y;

    Vector2() : x(0), y(0) {}
    Vector2(float _x, float _y) : x(_x), y(_y) {}
    Vector2(const Vector& v) : x(v.x), y(v.y) {}
    void Normalize();

#ifdef NWN_CLASS_EXTENSION_Vector2
    NWN_CLASS_EXTENSION_Vector2
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Vector2)
#endif
