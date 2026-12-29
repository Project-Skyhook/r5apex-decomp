// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Render context frame-delta timing helper matched under /fp:precise.

#include <stddef.h>
#include <stdint.h>

typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    double g_lastTime182_sh;
    float g_outVal182_sh;
    s32 g_frame182_sh;
    u32 g_flags182_sh;
    s32 g_curFrame182_sh;
    float g_prevDt182_sh;
    float g_lastDt182_sh;
}

// @decomp va=0x1403d2090 size=112 status=cleaned symbol=CMatRCtx_vfunc182_sh
extern "C" DECOMP_NOINLINE void CMatRCtx_vfunc182_sh(void* self, float now) {
    double dNow = static_cast<double>(now);
    double dt = dNow - g_lastTime182_sh;
    if (dt < static_cast<double>(0.0001f)) {
        dt = static_cast<double>(0.0001f);
    } else if (dt > 1.0) {
        dt = 1.0;
    }
    float prev = g_lastDt182_sh;
    g_flags182_sh |= 4u;
    g_frame182_sh = g_curFrame182_sh;
    g_lastTime182_sh = dNow;
    g_outVal182_sh = static_cast<float>(dt);
    g_prevDt182_sh = prev;
    g_lastDt182_sh = static_cast<float>(dNow);
}
