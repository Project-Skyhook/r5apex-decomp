#include "tier0/platform.h"

namespace
{
struct PassTable
{
    u64 avail[2];
    u8 enabled[4];
    u8 activeMask[24];
    u32 counts[2][23];
    u32 maxTotal;
};

static_assert(offsetof(PassTable, maxTotal) == 0xe4, "Render pass peak offset");

extern "C" PassTable g_RenderPasses_14D3FC4D0;
}

// @decomp va=0x140408a50 symbol=UpdateRenderPassPeak_140408A50 status=cleaned name=sub_140408a50 subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateRenderPassPeak_140408A50()
{
    for (size_t pass = 0; pass < 2; ++pass)
    {
        if (!g_RenderPasses_14D3FC4D0.enabled[pass])
            continue;

        u32 total = 0;
        u8 anyActive = 0;
        for (size_t i = 0; i < 23; ++i)
        {
            const u32 c = g_RenderPasses_14D3FC4D0.counts[pass][i];
            if (c)
            {
                anyActive = (anyActive || g_RenderPasses_14D3FC4D0.activeMask[i]) ? 1 : 0;
                total += c;
            }
        }
        u32 best = g_RenderPasses_14D3FC4D0.maxTotal;
        best = (best < total) ? total : best;
        g_RenderPasses_14D3FC4D0.maxTotal = best;
    }
}
