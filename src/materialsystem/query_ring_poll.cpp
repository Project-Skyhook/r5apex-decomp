#include "tier0/platform.h"

namespace
{
struct QueryRing
{
    void* queries[4];
    s32 result;
    u32 pad24;
    s32 startIdx;
    u8 pending[4];
    QueryRing* next;
    QueryRing* prev;
};
struct DeviceContext
{
    struct Vtbl
    {
        void* pad0[29];
        s32 (*GetData)(DeviceContext*, void* query, void* data, u32 dataSize, u32 flags);
    }* vtbl;
};
extern "C" DeviceContext* g_pImmediateCtx_14D3F7F10;
}

// @decomp va=0x1403ddd80 symbol=QueryRing_Poll status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void QueryRing_Poll(void*, QueryRing* ring)
{
    if (!ring)
        return;
    if (ring->next == ring && ring->prev != ring)
        return;
    for (s32 i = 0; i < 4; ++i)
    {
        s32 slot = (ring->startIdx + i) % 4;
        void* q = ring->queries[slot];
        if (!q || !ring->pending[slot])
            continue;
        s32 data[2];
        s32 hr = g_pImmediateCtx_14D3F7F10->vtbl->GetData(g_pImmediateCtx_14D3F7F10, q, data, 8, 1);
        s32 val = hr == 0 ? data[0] : (hr == 1 ? -1 : -2);
        if (val >= 0)
        {
            ring->result = val;
            ring->pending[slot] = 0;
        }
    }
}
