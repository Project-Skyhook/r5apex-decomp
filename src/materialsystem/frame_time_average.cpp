// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct RingTimes
{
    u8 pad00[0x1000];
    f64 times[512];   // 0x1000
    u8 pad2000[0x2008];
    s32 startIdx;     // 0x4008
    s32 endIdx;       // 0x400c
    u8 pad4010[0x10];
};
struct RingCtx
{
    struct Vtbl
    {
        void* pad0[137];
        void (*GetTimes)(RingCtx*, RingTimes* out); // +0x448
    }* vtbl;
};
struct ConVarFlt { u8 pad00[0x68]; f32 value; };
extern "C" ConVarFlt* g_pConVar_141883138;

}

// @decomp va=0x1403c4a50 symbol=Render_AvgFrameTime_1403C4A50 status=cleaned name=Render_AvgFrameTime subsys=rendering
extern "C" DECOMP_NOINLINE f64 Render_AvgFrameTime_1403C4A50(RingCtx* self)
{
    RingTimes data;
    self->vtbl->GetTimes(self, &data);
    s32 end = data.endIdx & 0x1ff;
    s32 start = data.startIdx & 0x1ff;
    f64 endTime = data.times[end];
    f64 cutoff = endTime - static_cast<f64>(g_pConVar_141883138->value);
    const f64* cur = data.times;
    for (s32 i = 0; i < 512; ++i, ++cur)
    {
        if (cutoff > *cur && data.times[(i + 1) % 512] >= cutoff)
        {
            start = i;
            break;
        }
    }
    s32 count = (start > end) ? (end - start + 512) : (end - start);
    return (endTime - data.times[start]) / static_cast<f64>(count);
}
