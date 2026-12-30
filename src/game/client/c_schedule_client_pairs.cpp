#include "tier0/platform.h"
#include <intrin.h>

namespace
{
#pragma pack(push, 4)
struct JobSlot
{
    void* context;
    void (*callback)();
    u8 queue;
    u8 flags;
    u16 reserved;
    u64 count;
    u32 start;
    u64 state;
    u64 dependencies;
    u64 range;
    u64 stride;
};
#pragma pack(pop)
static_assert(sizeof(JobSlot) == 64, "job slot size");

extern "C"
{
    extern JobSlot g_Jobs_167EE3E00[];
    extern u8 g_Queue_14D40B3FC;
    u32 Allocate_14045CDF0();
    void Queue_14045A9D0(u8, u32);
    void Signal_14045A700(u8, s64);
    void Wait_14045BF20(u32, s32, s64);
}

extern "C"
{
    extern u32 g_Count_1680A0968;
    extern u8 g_Pending_14D41474A;
    extern u8 g_Active_14D413E16;
    void UpdatePairs_140609DE0();
}
}

// @decomp va=0x140609e50 symbol=SchedulePairs_140609E50 status=cleaned name=SchedulePairs subsys=client_entities
extern "C" DECOMP_NOINLINE void SchedulePairs_140609E50(u32* __restrict result)
{
    s64 count = static_cast<s32>((g_Count_1680A0968 >> 1) + 1);
    const u8 queue = g_Queue_14D40B3FC;
    g_Pending_14D41474A = 0;
    g_Active_14D413E16 = 1;
    u32 handle;
    if (!count)
        handle = 0x3000;
    else
    {
        u32 index = Allocate_14045CDF0();
        JobSlot& slot = g_Jobs_167EE3E00[index];
        u32 generation = static_cast<u32>(slot.state >> 32) & ~0xfffu;
        slot.stride = 2;
        handle = generation | index | 0x3000;
        slot.queue = queue;
        slot.flags = 1;
        slot.count = 1;
        const u64 range = (((static_cast<u64>(handle) & ~0x3fffull) << 16) | static_cast<u64>(count)) << 24;
        const u64 empty = 0;
        slot.range = range;
        slot.context = nullptr;
        slot.callback = UpdatePairs_140609DE0;
        slot.reserved = static_cast<u16>(empty);
        _ReadBarrier();
        slot.start = static_cast<u32>(empty);
        slot.dependencies = empty;
        Queue_14045A9D0(queue, index);
        Signal_14045A700(queue, count);
    }
    *result = handle;
    Wait_14045BF20(handle, 0, -1);
    *result = 0x3000;
    g_Active_14D413E16 = 0;
}
