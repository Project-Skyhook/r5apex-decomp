#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Setting
{
    byte reserved[0x6c];
    int value;
};
using Predicate = bool (*)(void*);
using Callback = void (*)();
extern "C" Setting* g_Wait_141985C88;
extern "C" Setting* g_Timeout_141F075A8;
extern "C" Callback g_DrainCallbacks_1635A72A0[3];
extern "C" bool WaitForPredicate_14045BAC0(Predicate, void*, s64, s64);

struct IndexRing
{
    byte* data;
    u32 capacity;
    u32 write;
    volatile u32 read;
};

extern "C" bool Idle_1401B3480(void*);

static FORCEINLINE void Wait()
{
    if (g_Wait_141985C88->value == 0)
        _mm_pause();
    else
    {
        int count = 3;
        Callback* last = g_DrainCallbacks_1635A72A0 + 3;
        while (count)
        {
            Callback callback = *--last;
            --count;
            if (callback)
                callback();
        }
        WaitForPredicate_14045BAC0(Idle_1401B3480, nullptr, -1, g_Timeout_141F075A8->value ? -1LL : 0LL);
    }
}
}

// @decomp va=0x1403de300 symbol=RenderWait_1403DE300 status=cleaned name=RenderWait subsys=rendering
extern "C" DECOMP_NOINLINE void RenderWait_1403DE300(int skip, Predicate predicate, void* context)
{
    if (!g_Wait_141985C88->value)
    {
        _mm_pause();
        return;
    }
    if (!skip)
    {
        Callback* last = g_DrainCallbacks_1635A72A0 + 3;
        for (int i = 3; i; )
        {
            Callback fn = *--last;
            --i;
            if (fn)
                fn();
        }
    }

    while (!WaitForPredicate_14045BAC0(predicate, context, -1, g_Timeout_141F075A8->value ? -1LL : 0LL))
    {
        if (predicate(context))
            break;
        _mm_pause();
    }
}

// @decomp va=0x1403cd7f0 symbol=AllocDynamicIndex_1403CD7F0 status=cleaned name=AllocDynamicIndex subsys=rendering
extern "C" DECOMP_NOINLINE void* AllocDynamicIndex_1403CD7F0(void* pool, int requestedBytes)
{
    auto* ring = static_cast<IndexRing*>(pool);
    const u32 bytes = static_cast<u32>(requestedBytes);
    const u32 previous = ring->write;
    u32 start = previous;
    if (start + bytes > ring->capacity)
    {
        while (ring->read > previous)
            Wait();
        ring->write = 0;
        start = 0;
    }

    while (ring->capacity - ((start - ring->read) & (ring->capacity - 1)) <= bytes)
    {
        if (ring->read == previous)
        {
            byte* data = ring->data;
            ring->write = 0;
            ring->read = 0;
            return data;
        }
        Wait();
    }
    return ring->data + start;
}
