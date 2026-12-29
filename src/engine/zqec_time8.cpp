// Engine core: resets timed accumulator state fields to defaults.
#include "tier0/platform.h"
#include <string.h>

namespace
{
#pragma pack(push, 4)
struct State
{
    byte reserved[16];
    int flags;
    float weights[24];
    int count;
    int pad;
    int mode;
    int pad2;
    int timestamp;
    int elapsed;
    s64 ticks;
};
#pragma pack(pop)

extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
}

FORCEINLINE s64 Milliseconds()
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
    {
        g_Time_14D40BAE8 += 1.0 / 66.0;
        return s64(g_Time_14D40BAE8 * 1000.0);
    }
    s64 counter;
    QueryPerformanceCounter(&counter);
    return (counter - g_BaseCounter_167F4F4C0) / g_TicksPerMs_167EDD930;
}
}

// @decomp va=0x14020cea0 symbol=ResetTimedState_14020CEA0 status=cleaned name=ResetTimedState subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetTimedState_14020CEA0(State* __restrict state)
{
    state->ticks = 0;
    state->flags = 0;
    memset(state->reserved, 0, sizeof(state->reserved));
    state->mode = 0;
    for (int i = 0; i < 24; ++i)
        state->weights[i] = 1.0f;
    state->count = 0;
    state->timestamp = int(Milliseconds());
    state->elapsed = 0;
}
