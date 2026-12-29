// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// CUniformRandomStream implementation (vphysics / mathlib).

#include <stddef.h>
#include <stdint.h>
#include <cmath>
#include <xmmintrin.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct RTL_CRITICAL_SECTION_rs {
    u8 opaque[0x28];
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION_rs* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION_rs* cs);
}

struct AutoLock_rs {
    RTL_CRITICAL_SECTION_rs& m_cs;
    AutoLock_rs(RTL_CRITICAL_SECTION_rs& cs) : m_cs(cs) {
        EnterCriticalSection(&m_cs);
    }
    ~AutoLock_rs() {
        LeaveCriticalSection(&m_cs);
    }
};

static __forceinline float FloatMin_rs(float a, float b) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

class CUniformRandomStream_rs {
public:
    virtual ~CUniformRandomStream_rs() = default;
    s32 m_idum;                      // +0x08
    s32 m_iy;                        // +0x0c
    RTL_CRITICAL_SECTION_rs m_cs;    // +0x10

    s32 GenerateRandomNumber();
    s32 GenerateRandomNumberInline() {
        AutoLock_rs lock(m_cs);
        if (m_idum <= 0) {
            m_idum = -m_idum;
            if (m_idum < 1) {
                m_idum = 1;
            }
        }
        s32 k = m_idum / 44488;
        m_idum = 48271 * (m_idum - k * 44488) - 3399 * k;
        if (m_idum < 0) {
            m_idum += 0x7fffffff;
        }
        return m_idum;
    }

    float RandomFloat(float flLow, float flHigh);
    float RandomFloatExp(float flMinVal, float flMaxVal, float flExponent);
    s32 RandomInt(s32 lLow, s32 lHigh);
};

// @decomp va=0x14059ffd0 size=135 status=cleaned symbol=?GenerateRandomNumber@CUniformRandomStream_rs@@QEAAHXZ
DECOMP_NOINLINE s32 CUniformRandomStream_rs::GenerateRandomNumber() {
    AutoLock_rs lock(m_cs);
    if (m_idum <= 0) {
        m_idum = -m_idum;
        if (m_idum < 1) {
            m_idum = 1;
        }
    }
    s32 k = m_idum / 44488;
    m_idum = 48271 * (m_idum - k * 44488) - 3399 * k;
    if (m_idum < 0) {
        m_idum += 0x7fffffff;
    }
    return m_idum;
}

// @decomp va=0x1405a0060 size=81 status=cleaned symbol=?RandomFloat@CUniformRandomStream_rs@@QEAAMMM@Z
DECOMP_NOINLINE float CUniformRandomStream_rs::RandomFloat(float flLow, float flHigh) {
    float fl = static_cast<float>(GenerateRandomNumber()) * (1.0f / 2147483648.0f);
    fl = FloatMin_rs(fl, 0.99999988f);
    return (flHigh - flLow) * fl + flLow;
}

// @decomp va=0x1405a00c0 size=124 status=cleaned symbol=?RandomFloatExp@CUniformRandomStream_rs@@QEAAMMMM@Z
DECOMP_NOINLINE float CUniformRandomStream_rs::RandomFloatExp(
    float flMinVal, float flMaxVal, float flExponent)
{
    float fl = static_cast<float>(GenerateRandomNumber()) * (1.0f / 2147483648.0f);
    fl = FloatMin_rs(fl, 0.99999988f);
    if (flExponent != 1.0f) {
        fl = powf(fl, flExponent);
    }
    return (flMaxVal - flMinVal) * fl + flMinVal;
}

// @decomp va=0x1405a0140 size=232 status=cleaned symbol=?RandomInt@CUniformRandomStream_rs@@QEAAHHH@Z
DECOMP_NOINLINE s32 CUniformRandomStream_rs::RandomInt(s32 lLow, s32 lHigh) {
    u32 x = static_cast<u32>(lHigh - lLow) + 1;
    if (x <= 1 || static_cast<u32>(lHigh - lLow) > 0x7fffffffu) {
        return lLow;
    }
    u32 maxAcceptable = 0x7fffffffu - (0x80000000u % x);
    u32 n;
    do {
        n = static_cast<u32>(GenerateRandomNumberInline());
    } while (n > maxAcceptable);
    return lLow + static_cast<s32>(n % x);
}
