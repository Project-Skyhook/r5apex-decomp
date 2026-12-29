// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Engine core rate timer helper.
#include <intrin.h>

typedef unsigned long long u64;

struct RateTimer {
    double m_interval;             // 0x00
    volatile long long m_lastTick; // 0x08

    __declspec(noinline) bool TryAcquire();
};

extern "C" {
    extern int (__fastcall* QueryPerformanceCounter_imp)(long long* out);   // 0x141296828
    extern int (__fastcall* QueryPerformanceFrequency_imp)(long long* out); // 0x141296848
}

// @decomp va=0x14027ab60 size=128 status=cleaned symbol=?TryAcquire@RateTimer@@QEAA_NXZ
__declspec(noinline) bool RateTimer::TryAcquire() {
    struct LI { long long q; };
    LI now, freq;
    QueryPerformanceCounter_imp(&now.q);
    long long prev = m_lastTick;
    QueryPerformanceFrequency_imp(&freq.q);
    if (static_cast<double>(static_cast<u64>(now.q - prev)) / static_cast<double>(freq.q) < m_interval)
        return false;
    return _InterlockedCompareExchange64(&m_lastTick, now.q, prev) == prev;
}
