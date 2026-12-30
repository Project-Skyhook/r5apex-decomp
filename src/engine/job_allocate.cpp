// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) u32 g_JobThreadIndex;
extern "C" bool JT_HelpPredFreeJob_14045A6D0(void*);
extern "C" void JT_HelpWithJobTypesOrSleep_14045A1D0(bool (*)(void*), void*, u64, void*, void*, bool);

struct JtThreadJobCache
{
    u8 pad[0x1c];
    u16 head;
    u16 tail;
    u64 packed[4];
};
static_assert(sizeof(JtThreadJobCache) == 0x40, "JtThreadJobCache");

extern JtThreadJobCache g_jtJobCaches_167F4CA40[32];
extern volatile __int64 g_jtRingState_167EDD980;
extern u8 g_jtJobPoolBase_167EDD940[];

static FORCEINLINE bool TryPopFreeRing(JtThreadJobCache* cache)
{
    const u64 kHeadMask = 0xff00000000ull;
    const u64 kHeadInc  = 0x0100000000ull;
    u64 state = (u64)g_jtRingState_167EDD980;
    if (((state ^ (state >> 8)) & kHeadMask) == 0)
        return false;
    do
    {
        u64 idxField = state & kHeadMask;
        u64 nextInput = state - idxField + ((idxField + kHeadInc) & kHeadMask);
        const u64 nextBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(nextInput));
        u64 next = static_cast<u64>(nextBits);
        const u64* entries = reinterpret_cast<const u64*>(g_jtJobPoolBase_167EDD940 + 0x6de00);
        size_t index = idxField >> 31;
        u64 lo = entries[index];
        u64 hi = entries[index + 1];
        u64 prev = (u64)_InterlockedCompareExchange64(&g_jtRingState_167EDD980, (__int64)next, (__int64)state);
        if (prev == state)
        {
            cache->packed[0] = lo;
            cache->packed[1] = hi & 0x00ffffffffffffffull;
            cache->head = 1;
            cache->tail = 8;
            return true;
        }
        state = prev;
    } while (((state ^ (state >> 8)) & kHeadMask) != 0);
    return false;
}

// @decomp va=0x14045cdf0 symbol=JT_AllocateJob status=cleaned name=JT_AllocateJob subsys=engine_core
extern "C" DECOMP_NOINLINE u32 JT_AllocateJob()
{
    JtThreadJobCache* cache = &g_jtJobCaches_167F4CA40[g_JobThreadIndex];
    u32 head = cache->head;
    while (head == cache->tail)
    {
        const u64 kHeadMask = 0xff00000000ull;
        u64 state = (u64)g_jtRingState_167EDD980;
        if (((state ^ (state >> 8)) & kHeadMask) != 0)
        {
            if (TryPopFreeRing(cache))
                return (u32)(cache->packed[0] & 0x7ffu);
        }
        else
        {
            JT_HelpWithJobTypesOrSleep_14045A1D0(JT_HelpPredFreeJob_14045A6D0, cache, (u64)-1, nullptr, (void*)&g_jtRingState_167EDD980, false);
        }
        head = cache->head;
    }
    cache->head = (u16)((head + 1) & 0xf);
    u64 word = cache->packed[head >> 2];
    return (u32)((word >> ((head & 3) * 11)) & 0x7ffu);
}
