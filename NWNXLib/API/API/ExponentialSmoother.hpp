#pragma once
#include "nwn_api.hpp"

#include <cstddef>
#include <ctime>

#include "CExoBase.hpp"
#include "CExoTimers.hpp"
#include "Support.hpp"

struct ExponentialSmoother;

inline time_t GetUnixTimestamp();

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(ExponentialSmoother)
#endif

struct ExponentialSmoother
{
    double m_span;
    double m_rate;
    double m_last;
    time_t m_prev;

    ExponentialSmoother(double span = 60.0) : m_span(span), m_rate(0), m_last(0), m_prev(GetUnixTimestamp()) {}

#ifdef NWN_CLASS_EXTENSION_ExponentialSmoother
    NWN_CLASS_EXTENSION_ExponentialSmoother
#endif
};

inline time_t GetUnixTimestamp()
{
    return g_pExoBase->m_pcExoTimers->GetUnixTimestamp();
}

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(ExponentialSmoother)
#endif
