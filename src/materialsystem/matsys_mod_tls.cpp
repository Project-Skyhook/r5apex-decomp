// @decomp-ltcg
// @decomp-flags /GA /fp:precise
// @decomp-remove-flags /GT /fp:fast
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* reserved[190];
        void (*Finish)(Context*);
    }* methods;
};
struct Renderer
{
    byte reserved[0x9b8];
    void* firstTarget;
    void* secondTarget;
};
struct Setting { byte pad[108]; int enabled; };
struct Stats
{
    double interval, last, peak;
    bool ready;
    double value;
    byte pad[40];
    u32 index, count;
    float history[1024];
    byte rest[0x2060-0x1058];
    double period, time;
    bool pending;
    int flags;
    int cursor;
    int events[1024];
};
// The context pointer follows 24 bytes of per-thread state.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_FrameStatsThreadPrefix")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_FrameStatsThreadPrefix[0x18] = {};
#pragma comment(linker, "/alternatename:g_RenderContext_18=g_FrameStatsContextSlot")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) Context* g_FrameStatsContextSlot = nullptr;
    extern __declspec(thread) Context* g_RenderContext_18;
}
extern "C" Setting* g_StatsMode_1418839F8;
extern "C" Setting* g_StatsActive_141884178;
extern "C" Setting* g_StatsDetail_141880C18;
extern "C" int g_Current_14C1DB0C4, g_Flags_14C1DB0A8, g_Frames_14C1DF2D8;
extern "C" Stats g_Stats_14187B190;
extern "C" byte g_DetailA_141880E50[], g_DetailB_14187E670[];
extern "C" double Time_140466C00();
extern "C" void Render_UpdateFrameTimeBuckets_1403C4B70(Context*);
extern "C" void Update_1403C4CB0(Context*, void*);
extern "C" void Update_1403C4FE0(Context*, void*, void*);
extern "C" void Update_1403C59E0(Context*, void*);
extern "C" void Update_1403C6850();
extern "C" void Update_1403C6BB0(Context*, void*);
// These passes consume the context and first target. The second argument
// slot in their shared interface is unused.
struct Unused {};
extern "C" void DrawFrameGraph(Context*, void*);
static DECOMP_NOINLINE void Update_1403C6EE0(Context* ctx, Unused, void* input)
{
    DrawFrameGraph(ctx, input);
}
extern "C" void Update_1403C7B50(void*);
extern "C" void Update_1403C7EE0(Context*, void*);
extern "C" void DrawDetailedStats(Context*, void*);
static DECOMP_NOINLINE void Update_1403C8AC0(Context* ctx, Unused, void* input)
{
    DrawDetailedStats(ctx, input);
}
extern "C" void Update_1403C72E0(Context*, void*);
extern "C" void DrawFrameHistory(Context*, void*);
static DECOMP_NOINLINE void Update_1403C7550(Context* ctx, Unused, void* input)
{
    DrawFrameHistory(ctx, input);
}
}

// @decomp va=0x1403c9230 symbol=UpdateFrameStats_1403C9230 status=cleaned name=UpdateFrameStats subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateFrameStats_1403C9230(Renderer* renderer)
{
    Render_UpdateFrameTimeBuckets_1403C4B70(g_RenderContext_18);
    void* first = renderer->firstTarget;
    void* second = renderer->secondTarget;
    Context* ctx = g_RenderContext_18;
    if (g_StatsMode_1418839F8->enabled == 1)
        Update_1403C4CB0(ctx, second);
    else if (g_StatsMode_1418839F8->enabled == 2)
        Update_1403C4FE0(ctx, second, first);
    if (g_StatsActive_141884178->enabled)
        Update_1403C59E0(ctx, first);
    first = renderer->firstTarget;
    second = renderer->secondTarget;
    ctx = g_RenderContext_18;
    Update_1403C6850();
    Update_1403C6BB0(ctx, second);
    Update_1403C6EE0(ctx, {}, first);
    first = renderer->firstTarget;
    second = renderer->secondTarget;
    ctx = g_RenderContext_18;
    if (g_StatsDetail_141880C18->enabled)
    {
        Update_1403C7B50(g_DetailA_141880E50);
        Update_1403C7B50(g_DetailB_14187E670);
        Update_1403C7EE0(ctx, second);
        Update_1403C8AC0(ctx, {}, first);
        first = renderer->firstTarget;
        second = renderer->secondTarget;
        ctx = g_RenderContext_18;
    }
    Stats& stats = g_Stats_14187B190;
    if (g_Current_14C1DB0C4 > stats.peak)
        stats.peak = g_Current_14C1DB0C4;
    double until = stats.interval + stats.last;
    if (Time_140466C00() > until)
    {
        stats.value = stats.peak;
        stats.ready = true;
        stats.last = Time_140466C00();
        stats.peak = 0;
    }
    if (stats.ready)
    {
        double value = stats.value;
        stats.value = 0;
        stats.ready = false;
        stats.index = (stats.index + 1) & 1023;
        stats.history[stats.index] = float(value);
        stats.count = (stats.count + 1 < 1024) ? stats.count + 1 : 1024;
    }
    stats.flags |= g_Flags_14C1DB0A8;
    until = stats.period + stats.time;
    if (Time_140466C00() > until)
    {
        stats.pending = true;
        stats.time = Time_140466C00();
    }
    if (stats.pending)
    {
        int flags = stats.flags;
        stats.pending = false;
        stats.flags = 0;
        stats.events[stats.cursor] = flags;
        stats.cursor = (stats.cursor + 1) % 1024;
    }
    g_Flags_14C1DB0A8 = 0;
    Update_1403C72E0(ctx, second);
    Update_1403C7550(ctx, {}, first);
    g_RenderContext_18->methods->Finish(g_RenderContext_18);
    ++g_Frames_14C1DF2D8;
}
