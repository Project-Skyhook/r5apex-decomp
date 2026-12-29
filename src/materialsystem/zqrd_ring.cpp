// @decomp-flags /GA
// @decomp-remove-flag /GT
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) int g_ThreadQueueIndex_20;

namespace
{
struct Marker { void (*execute)(); u32 tag, reserved; };
struct Ring
{
    u64 size;
    byte* data;
    u32 offset;
    union
    {
        volatile u64 cursors;
        u32 published;
    };
    byte pad[32];
};
struct Timer { double interval; volatile s64 last; };
struct Setting { byte pad[108]; int enabled; };
extern "C" Ring g_Rings_1635A72C0[];
extern "C" Timer g_WrapTimer_1427D7D00;
extern "C" Timer g_WaitTimer_1427D7CF0;
extern "C" Setting* g_SyncQueryWait_141985C88;
extern "C" Setting* g_SyncQueryHelpJobs_141F075A8;
extern "C" __declspec(dllimport) int QueryPerformanceCounter(s64*);
extern "C" __declspec(dllimport) int QueryPerformanceFrequency(s64*);
extern "C" bool CanWrap_1403DE3D0(Ring*);
extern "C" bool Help_14045BAC0(bool (*)(Ring*), Ring*, u64, u64);
extern "C" void Wrap_1403DE2F0();
extern "C" void Yield_1403DE300(int, void (*)(), int);
extern "C" void Idle_1401B3480();

static FORCEINLINE void Poll(Timer& timer)
{
    s64 now, frequency;
    QueryPerformanceCounter(&now);
    s64 current = now;
    s64 last = timer.last;
    QueryPerformanceFrequency(&frequency);
    if (!(timer.interval > double(u64(current) - u64(last)) / frequency))
        _InterlockedCompareExchange64(&timer.last, current, last);
}
static FORCEINLINE bool Ready(Ring* ring)
{
    u32 read = ring->cursors >> 32;
    return read <= ring->offset && read != 0;
}
static FORCEINLINE bool Help(Ring* ring)
{
    return Help_14045BAC0(CanWrap_1403DE3D0, ring, ~0ull, g_SyncQueryHelpJobs_141F075A8->enabled ? ~0ull : 0);
}
static FORCEINLINE u32 Available(Ring* ring, u32 offset)
{
    u32 read = ring->cursors >> 32;
    return ((read - offset - 1) & (u32(ring->size) - 1)) + 1;
}
}

// @decomp va=0x1403de3f0 symbol=WaitForRingSpace_1403DE3F0 status=cleaned name=WaitForRingSpace subsys=rendering
extern "C" DECOMP_NOINLINE void WaitForRingSpace_1403DE3F0(int index, size_t bytes)
{
    Ring* ring = &g_Rings_1635A72C0[index];
    u32 offset = ring->offset;
    if (offset + bytes > ring->size - sizeof(Marker))
    {
        if (!Ready(ring))
        {
            if (index == 2)
                Poll(g_WrapTimer_1427D7D00);
            if (!g_SyncQueryWait_141985C88->enabled)
                _mm_pause();
            else
                while (!Help(ring) && !Ready(ring))
                    _mm_pause();
        }
        if (ring->published == ring->offset)
        {
            auto* marker = reinterpret_cast<Marker*>(ring->data + ring->offset);
            marker->execute = Wrap_1403DE2F0;
            marker->tag = ~0u;
            marker->reserved = 0;
        }
        ring->offset = offset = 0;
    }

    if (Available(ring, offset) > bytes)
        return;
    do
    {
        if (index >= 2)
            Poll(g_WaitTimer_1427D7CF0);
        Yield_1403DE300(g_ThreadQueueIndex_20, Idle_1401B3480, 0);
    } while (Available(ring, offset) <= bytes);
}
