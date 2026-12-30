// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:strict
#include "tier0/platform.h"

extern "C" float Sqrt_141203A58(float);
extern "C" float Log_1412029F0(float);

namespace
{
struct IUniformRandVtbl { u8 pad00[0x10]; float (*RandomFloat)(void*, float, float); };
struct IUniformRand { IUniformRandVtbl* vtbl; };
extern "C" byte g_gaussCS_164201458[40];
extern "C" IUniformRand* g_pRandStream_164201448;
extern "C" IUniformRand g_defaultRand_141739BF8;
extern "C" u8 g_bGaussHasSpare_164201450;
extern "C" float g_fGaussSpare_164201454;

extern "C"
{
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}

struct RandomLock
{
    RandomLock() { EnterCriticalSection(&g_gaussCS_164201458); }
    ~RandomLock() { LeaveCriticalSection(&g_gaussCS_164201458); }
};
}

// @decomp va=0x1405a0240 symbol=RandomGaussian_1405A0240@@24 status=cleaned name=RandomGaussianFloat subsys=physics
extern "C" DECOMP_NOINLINE float __vectorcall RandomGaussian_1405A0240(float, float mean, float stdDev)
{
    RandomLock lock;
    IUniformRand* stream = g_pRandStream_164201448;
    if (!stream)
        stream = &g_defaultRand_141739BF8;
    float z;
    if (!g_bGaussHasSpare_164201450)
    {
        float x1, x2, w;
        do
        {
            x1 = 2.0f * stream->vtbl->RandomFloat(stream, 0.0f, 1.0f) - 1.0f;
            x2 = 2.0f * stream->vtbl->RandomFloat(stream, 0.0f, 1.0f) - 1.0f;
            w = x1 * x1 + x2 * x2;
        } while (w > 1.0f || w == 0.0f);
        w = Sqrt_141203A58((-2.0f * Log_1412029F0(w)) / w);
        g_fGaussSpare_164201454 = x1 * w;
        z = x2 * w;
        g_bGaussHasSpare_164201450 = 1;
    }
    else
    {
        z = g_fGaussSpare_164201454;
        g_bGaussHasSpare_164201450 = 0;
    }
    return z * stdDev + mean;
}
