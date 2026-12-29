// @decomp-flags /fp:precise
// Source Engine: Engine core floating-point vector tolerance and perf-frequency helpers (/fp:precise).
#include "tier0/platform.h"
#include <math.h>

struct EngineVec3
{
    float x, y, z;
};

struct PerfInfo
{
    u64 pad00;
    u64 freq; // +0x08
};

extern u64 g_PerfFreq; // 0x14d40bab8
extern f64 g_PerfToMs; // 0x14d40bac0
extern f64 g_PerfToUs; // 0x14d40bac8

extern "C" PerfInfo* Engine_GetPerfInfo(); // 0x140463890

// @decomp va=0x1401c8420 symbol=Engine_VectorsAreEqual status=cleaned name=sub_1401c8420 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_VectorsAreEqual(const EngineVec3* a, const EngineVec3* b, float tol)
{
    if ((float)fabs(a->x - b->x) > tol)
        return false;
    if ((float)fabs(a->y - b->y) > tol)
        return false;
    return (float)fabs(a->z - b->z) <= tol;
}

// @decomp va=0x1402299f0 symbol=Engine_InitPerfFreq status=cleaned name=sub_1402299f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_InitPerfFreq()
{
    u64 freq = Engine_GetPerfInfo()->freq;
    g_PerfFreq = freq;
    f64 df = (f64)freq;
    g_PerfToUs = 1000000.0 / df;
    g_PerfToMs = 1000.0 / df;
}
