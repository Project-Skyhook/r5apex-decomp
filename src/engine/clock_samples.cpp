// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>
#include <cstring>

namespace
{
struct Clock
{
    float offsets[4];
    int cursor;
    float samples[24];
    int index;
    float scale;
    float correction, period;
    unsigned lastMs;
    float lastTime;
    int tick;
};
struct Setting { byte pad[104]; float value; int integer; };
extern "C"
{
    unsigned Milliseconds_140466C70();
    extern float g_Time_14180A140;
    extern float g_TickInterval_141740D60;
    extern Setting* g_TimeScale_141740CF8;
    extern Setting* g_TickRate_141809EE8;
    extern int g_Mode_141809DDC;
    extern Setting* g_AlternateDelay_141733628;
    extern Setting* g_Delay_141732788;
    extern Setting* g_Correction_141731E48;
    extern float g_Deadline_141822D80;
}

static FORCEINLINE float Larger(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float Smaller(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
}

// @decomp va=0x14020d030 symbol=UpdateClock_14020D030 status=cleaned name=UpdateClock subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateClock_14020D030(Clock* clock, int tick)
{
    clock->tick = tick;
    float time = g_Time_14180A140;
    float serverTime = float(tick) * g_TickInterval_141740D60;
    unsigned now = Milliseconds_140466C70();
    unsigned delta = now - clock->lastMs;
    float seconds = float(delta) * 0.001f;
    clock->lastMs = now;
    float elapsed = serverTime - clock->lastTime;
    clock->lastTime = serverTime;
    clock->samples[clock->index] = (seconds / elapsed) * g_TimeScale_141740CF8->value;
    clock->index = (clock->index + 1u) % 24;

    // Discard the two lowest and four highest timing ratios.
    float samples[24];
    memcpy(samples, clock->samples, sizeof(samples));
    std::sort(samples, samples + 24, std::less<float>());
    float sum = 0.f;
    for (int i = 2; i < 20; ++i)
        sum += samples[i];
    clock->scale = Smaller(Larger(0.1f, 18.f / sum), 1.f);

    float interval = 1.f / g_TickRate_141809EE8->integer;
    float start = serverTime - interval;
    float delay = g_Mode_141809DDC == 3
        ? g_AlternateDelay_141733628->value : g_Delay_141732788->value;
    start += Larger(1.f, g_TimeScale_141740CF8->value) * (delay * 0.001f);
    float end = start + interval;
    g_Deadline_141822D80 = end + 0.5f;

    // Reset the recent offsets when the clock falls too far behind.
    if (start - 0.2f > time)
    {
        g_Time_14180A140 = start;
        memset(clock->offsets, 0, sizeof(clock->offsets));
        return;
    }
    if (time > end)
        g_Time_14180A140 = time = end;
    if (time > start)
    {
        clock->correction = time - start;
        clock->period = Larger(end - start, g_Correction_141731E48->value * 0.001f);
    }
    else
    {
        clock->correction = 0.f;
    }
    clock->offsets[clock->cursor] = time - start;
    clock->cursor = (clock->cursor + 1) % 4;
}
