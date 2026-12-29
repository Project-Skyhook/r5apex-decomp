#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct QueryData { u64 frequency; int disjoint; };
struct Context
{
    struct Methods
    {
        void* slots[29];
        int (*GetData)(Context*, void*, void*, u32, u32);
    }* methods;
};
struct Settings { byte pad[108]; int mode; };
extern "C" void* g_Frames_1671FC660[];
extern "C" u32 g_Frame_1671FC768;
extern "C" void Render_EndFrameFence_140407BC0();
extern "C" void RecordFrameTime_140403770();
extern "C" void EndFrame_140415D70();
extern "C" Context* g_Context_14D3F7F10;
struct QueryState { u32 counts[2]; u32 index; };
extern "C" QueryState g_State_14D3FD058;
extern "C" void* g_DisjointQueries_14D3FC848[2];
extern "C" void* g_Timestamps_14D3FC858[2][64];
extern "C" u64* g_Results_14D3FCC58[2][64];
extern "C" Settings* g_Settings_141985BE8;
extern "C" void RenderImpl_1403DE820();
extern "C" u32 g_FrameCount_1635A728C;
extern "C" volatile long g_Pending_1635A7290;
extern "C" volatile s64 g_Signal_167F4B600;
extern "C" void Notify_14045A160(int);
}

// @decomp va=0x1403de970 symbol=FinishFrame_1403DE970 status=cleaned name=FinishFrame subsys=rendering
extern "C" DECOMP_NOINLINE void FinishFrame_1403DE970()
{
    if (g_Frames_1671FC660[g_Frame_1671FC768])
    {
        Render_EndFrameFence_140407BC0();
        RecordFrameTime_140403770();
        EndFrame_140415D70();

        // Read timestamps from the previous frame and convert ticks to microseconds.
        u32 index = g_State_14D3FD058.index ^ 1;
        if (g_State_14D3FD058.counts[index])
        {
            QueryData data;
            int status = g_Context_14D3F7F10->methods->GetData(g_Context_14D3F7F10,
                g_DisjointQueries_14D3FC848[index], &data, sizeof(data), 1);
            if (!data.disjoint && status >= 0 && data.frequency)
            {
                auto* queries = g_Timestamps_14D3FC858[index];
                for (u32 i = 0; i < g_State_14D3FD058.counts[index]; ++i)
                {
                    u64 time;
                    g_Context_14D3F7F10->methods->GetData(g_Context_14D3F7F10,
                        queries[i], &time, sizeof(time), 1);
                    *g_Results_14D3FCC58[index][i] = time * 1000000 / data.frequency;
                }
            }
            else
            {
                for (u32 i = 0; i < g_State_14D3FD058.counts[index]; ++i)
                    *g_Results_14D3FCC58[index][i] = 0;
            }
            g_State_14D3FD058.counts[index] = 0;
        }
        g_State_14D3FD058.index ^= 1;
    }
    if (g_Settings_141985BE8->mode == 1)
        RenderImpl_1403DE820();
    ++g_FrameCount_1635A728C;
    if (_InterlockedExchange(&g_Pending_1635A7290, 0))
    {
        if (_InterlockedAnd64(&g_Signal_167F4B600, ~1ll) & 1)
            Notify_14045A160(1);
    }
}

