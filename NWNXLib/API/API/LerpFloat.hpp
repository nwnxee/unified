#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "LerpTimerType.hpp"
#include "totally_ordered.hpp"

struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(LerpFloat)
#endif

struct LerpFloat
{
    struct TimeType
    {
        struct World : totally_ordered<World>
        {
            uint32_t m_day;
            uint32_t m_time;

            World() : m_day(0), m_time(0) {}
        };

        uint64_t m_real;
        World m_world;
    };

    LerpTimerType m_timer_type;
    mutable float m_value_to;
    mutable float m_value_from;
    int m_lerp_type;
    float m_lerp_duration;
    float m_lerp_existing_progress;
    int m_behavior_flags;
    mutable int m_repeats_remaining;
    mutable TimeType m_lerp_start;
    mutable TimeType m_lerp_end;

    LerpFloat(float initial = 0.0) : m_timer_type(LerpTimerType::RealTime), m_value_to(initial), m_value_from(initial), m_lerp_type(0), m_lerp_duration(0.0), m_lerp_existing_progress(0.0), m_behavior_flags(0), m_repeats_remaining(0) {}
    LerpFloat(LerpTimerType type, float to, float from, int lerpType, float lerpDuration, float existingProgress = 0.0, int behaviorFlags = 0, int repeatsRemaining = 0) : m_timer_type(type), m_value_to(to), m_value_from(from), m_lerp_type(lerpType), m_lerp_duration(lerpDuration), m_lerp_existing_progress(existingProgress), m_behavior_flags(behaviorFlags), m_repeats_remaining(repeatsRemaining)
    {
        Refresh();
    }
    LerpFloat(const LerpFloat& other)
    {
        AdoptLerp(other);
        *this = other;
    }
    LerpFloat& operator=(const float& to)
    {
        AssignStatic(to);
        return *this;
    }
    LerpFloat& operator=(const LerpFloat& other)
    {
        AdoptLerp(other);
        return *this;
    }
    bool operator==(const LerpFloat& rhs) const
    {
        return m_value_to == rhs.m_value_to;
    }
    bool IsIdentity() const
    {
        return m_timer_type == LerpTimerType::RealTime &&
            m_value_to == 0.0 &&
            m_value_from == 0.0 &&
            m_lerp_type == 0 &&
            m_lerp_duration == 0.0 &&
            m_lerp_existing_progress == 0.0 &&
            m_behavior_flags == 0 &&
            m_repeats_remaining == 0;
    }
    float Value() const
    {
        return m_value_to;
    }
    float Progress() const;
    float Lerped() const;
    void WriteGFF(CResGFF* pRes, CResStruct* pStruct, char* szLabel) const;
    static LerpFloat ReadGFF(CResGFF* pRes, CResStruct* pStruct, char* szLabel, BOOL& bSuccess, float fDefault);
    void RefreshInternally() const;
    void AssignStatic(float to)
    {
        m_value_to = to;
        m_value_from = to;
        m_lerp_type = 0;
        m_lerp_duration = 0;
        m_lerp_existing_progress = 0.0;
        m_behavior_flags = 0;
        m_repeats_remaining = 0;
    }
    void AdoptLerp(const LerpFloat& other)
    {
        m_timer_type = other.m_timer_type;
        m_value_from = other.m_value_from;
        m_value_to = other.m_value_to;
        m_lerp_type = other.m_lerp_type;
        m_lerp_duration = other.m_lerp_duration;
        m_lerp_existing_progress = other.m_lerp_existing_progress;
        m_lerp_start = other.m_lerp_start;
        m_lerp_end = other.m_lerp_end;
        m_behavior_flags = other.m_behavior_flags;
        m_repeats_remaining = other.m_repeats_remaining;


        Refresh();
    }
    void Refresh();

#ifdef NWN_CLASS_EXTENSION_LerpFloat
    NWN_CLASS_EXTENSION_LerpFloat
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(LerpFloat)
#endif
