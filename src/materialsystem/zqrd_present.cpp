#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Box { u32 left, top, front, right, bottom, back; };
struct Context
{
    struct Methods
    {
        void* slots[28];
        void (*End)(Context*, void*);
        void* pad[17];
        void (*CopyRegion)(Context*, void*, u32, u32, u32, u32, void*, u32, Box*);
        void (*CopyResource)(Context*, void*, void*);
        void* pad2[2];
        void (*Clear)(Context*, void*, const float*);
    }* methods;
};
struct SwapChain
{
    struct Methods
    {
        void* slots[8];
        int (*Present)(SwapChain*, u32, u32);
    }* methods;
};
struct Entry { byte pad[16]; void* texture; byte rest[64]; };
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" short g_Source_167208974;
extern "C" u32 g_ReadbackSizes_167208950[2];
extern "C" u32 g_ReadbackIndex_167208960;
extern "C" void* g_Staging_167208980[2];
extern "C" Context* g_Context_14D3F7F10;
extern "C" u32 g_Next_14D3FBF70;
extern "C" double g_PresentTime_14D3F7F60[512];
extern "C" double Time_140466C00();
extern "C" byte g_Mode_14C1DB07F;
extern "C" byte g_Options_14C1DB07C;
extern "C" u32 g_Width_1671FC5B4, g_Height_1671FC5B8, g_Y_1671FC5BC;
extern "C" void* g_Source_1671FC5C0;
extern "C" void* g_Target_1671FC5C8;
extern "C" void* g_View_14D3F7F48;
extern "C" __declspec(dllimport) int QueryPerformanceCounter(u64*);
extern "C" u32 g_QueryIndex_14D3FD060;
extern "C" void* g_DisjointQueries_14D3FC848[2];
extern "C" SwapChain* g_SwapChain_1671FC598;
extern "C" u32 g_BackBuffer_1671FC7A8;
extern "C" u64 g_Frequency_1671FC7B0;
extern "C" u64* g_Result_1671FC7B8[2];
union Progress { u64 packed; struct { u32 completed, requested; }; };
extern "C" Progress g_Progress_1671FC7C8;
extern "C" u64 g_Start_1671FC7D0, g_Delta_1671FC7D8;
extern "C" u32 g_BufferCount_163F0F328;
}

// @decomp va=0x140403a10 symbol=PresentFrame_140403A10 status=cleaned name=PresentFrame subsys=rendering
extern "C" DECOMP_NOINLINE void PresentFrame_140403A10()
{
    if (g_ReadbackSizes_167208950[g_ReadbackIndex_167208960])
    {
        auto* ctx = g_Context_14D3F7F10;
        u64 index = u32(g_Source_167208974 - g_TextureBase_141322F68);
        ctx->methods->CopyResource(ctx, g_Staging_167208980[g_ReadbackIndex_167208960],
            g_TexturePages_167200588[index >> 7][index & 127].texture);
    }

    u32 frame = g_Next_14D3FBF70 & 511;
    g_PresentTime_14D3F7F60[frame] = Time_140466C00();
    u32 sync = g_Mode_14C1DB07F != 0;
    u32 interval = !(g_Options_14C1DB07C & 1) ? sync : 0;
    if (g_Mode_14C1DB07F >= 3)
        interval = 0;
    if (g_Width_1671FC5B4 > 0 && g_Height_1671FC5B8 > 0)
    {
        float color[4];
        _mm_storeu_ps(color, _mm_setzero_ps());
        auto* ctx = g_Context_14D3F7F10;
        ctx->methods->Clear(ctx, g_View_14D3F7F48, color);
        Box box;
        box.front = box.top = 0;
        box.right = g_Width_1671FC5B4;
        box.bottom = g_Height_1671FC5B8;
        box.back = 1;
        box.left = 0;
        ctx = g_Context_14D3F7F10;
        ctx->methods->CopyRegion(ctx, g_Target_1671FC5C8, 0, 0, g_Y_1671FC5BC, 0,
            g_Source_1671FC5C0, 0, &box);
    }

    u64 now;
    QueryPerformanceCounter(&now);
    auto* ctx = g_Context_14D3F7F10;
    ctx->methods->End(ctx, g_DisjointQueries_14D3FC848[g_QueryIndex_14D3FD060]);
    g_SwapChain_1671FC598->methods->Present(g_SwapChain_1671FC598, interval, 0);
    if (g_Progress_1671FC7C8.completed != g_Progress_1671FC7C8.requested)
    {
        *g_Result_1671FC7B8[g_Progress_1671FC7C8.packed & 1] =
            (now - g_Start_1671FC7D0 - g_Delta_1671FC7D8) * 1000000 / g_Frequency_1671FC7B0;
        ++g_Progress_1671FC7C8.completed;
    }
    QueryPerformanceCounter(&g_Start_1671FC7D0);
    g_BackBuffer_1671FC7A8 = (g_BackBuffer_1671FC7A8 + 1) % g_BufferCount_163F0F328;
}

