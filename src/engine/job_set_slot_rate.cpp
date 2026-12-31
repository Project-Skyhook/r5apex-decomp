// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// @decomp va=0x14045cce0 symbol=Engine_SetSlotRate_14045CCE0 status=cleaned subsys=engine_core
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float Floor_141201848(float);

namespace
{
struct JobTypeEntry
{
    u8 pad00[0x6c];
    s32 rateA; // +0x6c
    u32 rateB; // +0x70
    u8 pad74[0x0c];
};
static_assert(sizeof(JobTypeEntry) == 0x80, "JobTypeEntry");

struct JobPool
{
    u8 pad00[0x08];
    u32 numThreads;       // +0x08
    u8 pad0c[0x4480 - 0x0c];
    JobTypeEntry types[1]; // +0x4480
};

extern "C" JobPool g_jtPool_167EDD940;
} // namespace

extern "C" DECOMP_NOINLINE void Engine_SetSlotRate_14045CCE0(u8 typeIdx, s32 rateA, float weight)
{
    JobTypeEntry& entry = g_jtPool_167EDD940.types[typeIdx];
    const float w = weight + 0.25f;
    const float threads = static_cast<float>(g_jtPool_167EDD940.numThreads);
    entry.rateA = rateA;
    const float scale = 1.0f / (w * (threads - 1.0f) + 1.0f);
    const float value = Floor_141201848(scale * 65536.0f);
    entry.rateB = static_cast<u32>(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), _mm_set_ss(value))));
}
