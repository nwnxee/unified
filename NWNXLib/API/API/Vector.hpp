#pragma once
#include "nwn_api.hpp"

#include <algorithm>
#include <cstdint>

struct Vector;

inline float magnitudeSquared(const Vector& v);
inline Vector operator+(const Vector& a, const Vector& b);
inline Vector operator-(const Vector& a, const Vector& b);
inline Vector operator-(const Vector& v);
inline Vector operator*(const Vector& v, float s);
inline Vector operator*(float s, const Vector& v);
inline Vector operator/(const Vector& v, float s);
inline int32_t equal(const Vector & a, const Vector & b);
inline int32_t operator==(const Vector & a, const Vector & b);
inline int32_t operator!=(const Vector & a, const Vector & b);

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(Vector)
#endif

struct Vector
{
    float x;
    float y;
    float z;

    Vector() : x(0), y(0), z(0) {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    int IsZero() const
    {
        if (x==0 && y==0 && z==0) return 1; return 0;
    }
    operator float *()
    {
        return &x;
    }
    operator const float *() const
    {
        return (const float*)&x;
    }
    Vector& operator+=(const Vector& v);
    Vector& operator+=(float f);
    Vector& operator-=(const Vector& v);
    Vector& operator-=(float f);
    Vector& operator*=(float s);
    Vector& operator/=(float s);
    void Normalize();
    int32_t dimension() const
    {
        return 3;
    }
    void Clear()
    {
        x = 0; y = 0; z = 0;
    }
    void Clamp(float min, float max)
    {
        x = std::clamp(x, min, max); y = std::clamp(y, min, max); z = std::clamp(z, min, max);
    }

#ifdef NWN_CLASS_EXTENSION_Vector
    NWN_CLASS_EXTENSION_Vector
#endif
};

inline float magnitudeSquared(const Vector& v)
{
    return v.x*v.x + v.y*v.y + v.z*v.z;
}

inline Vector operator+(const Vector& a, const Vector& b)
{
    return Vector( a.x+b.x, a.y+b.y, a.z+b.z );
}

inline Vector operator-(const Vector& a, const Vector& b)
{
    return Vector( a.x-b.x, a.y-b.y, a.z-b.z );
}

inline Vector operator-(const Vector& v)
{
    return Vector( -v.x, -v.y, -v.z );
}

inline Vector operator*(const Vector& v, float s)
{
    return Vector( v.x*s, v.y*s, v.z*s );
}

inline Vector operator*(float s, const Vector& v)
{
    return Vector( v.x*s, v.y*s, v.z*s );
}

inline Vector operator/(const Vector& v, float s)
{
    if (s) return v*(1.0f/s); else return v;
}

inline int32_t equal(const Vector & a, const Vector & b)
{
    return (a.x==b.x && a.y==b.y && a.z==b.z);
}

inline int32_t operator==(const Vector & a, const Vector & b)
{
    return equal(a, b);
}

inline int32_t operator!=(const Vector & a, const Vector & b)
{
    return !equal(a, b);
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(Vector)
#endif
