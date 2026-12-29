// @decomp-flags /fp:precise
// Source Engine: Consumes queued host tick deltas under critical section and dispatches tick execution.
#include "tier0/platform.h"
#include <stdlib.h>

struct HostTickBatch
{
    double delta;
    int count;
    bool queued;
};
struct HostTickConVar
{
    u8 reserved[0x68];
    float scale;
    int value;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" char g_tickLock_160697A08[];
extern "C" HostTickBatch g_ticks_14B37C850;
extern "C" HostTickConVar* g_scale_141740CF8;
extern "C" HostTickConVar* g_force_141739958;
extern "C" float g_timeScale_16073B1D4;
extern "C" double g_lastTime_1696A9CB0;
extern "C" double g_accumulator_14B37C838;
extern "C" int g_tickIndex_16073AE10;
extern "C" int g_tickMode_16073AE08;
extern "C" int g_currentTick_141845010;
extern "C" int g_tickCount_141845018;
extern "C" double Time_140466C00();
extern "C" void RunTick_1402311E0(double, bool, bool);

// @decomp va=0x140231ad0 symbol=ProcessTickBatch_140231AD0 status=cleaned name=ProcessTickBatch_140231AD0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ProcessTickBatch_140231AD0()
{
    EnterCriticalSection(g_tickLock_160697A08);
    HostTickBatch batch = g_ticks_14B37C850;
    g_ticks_14B37C850.count = 0;
    g_ticks_14B37C850.queued = false;
    LeaveCriticalSection(g_tickLock_160697A08);

    double now = Time_140466C00();
    double elapsed = now - g_lastTime_1696A9CB0;
    g_lastTime_1696A9CB0 = now;
    elapsed = __max(0.0, elapsed);
    elapsed = __min(1.0, elapsed);
    g_accumulator_14B37C838 += elapsed * (g_timeScale_16073B1D4 * g_scale_141740CF8->scale);
    for (int i = 0; i < batch.count; ++i)
    {
        g_currentTick_141845010 = g_tickIndex_16073AE10;
        g_tickCount_141845018 = 1;
        bool first = i == 0;
        bool update = g_tickIndex_16073AE10 % 3 == 0 ||
                      ((g_tickMode_16073AE08 == 3 || batch.count < 3) && i == batch.count - 1) ||
                      g_force_141739958->value != 0;
        RunTick_1402311E0(batch.delta, first, update);
    }
}
