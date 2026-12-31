// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Engine core rate timer helper.
#include <intrin.h>

#include "tier0/platform.h"
#include "rate_timer.h"

extern "C" {
    __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* out);
    __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* out);
}

// @decomp va=0x14027ab60 size=128 status=cleaned symbol=?TryAcquire@RateTimer@@QEAA_NXZ
__declspec(noinline) bool RateTimer::TryAcquire() {
    struct LI { long long q; };
    LI now, freq;
    QueryPerformanceCounter(&now.q);
    long long prev = m_lastTick;
    QueryPerformanceFrequency(&freq.q);
    if (static_cast<double>(static_cast<u64>(now.q - prev)) / static_cast<double>(freq.q) < m_interval)
        return false;
    return _InterlockedCompareExchange64(&m_lastTick, now.q, prev) == prev;
}
