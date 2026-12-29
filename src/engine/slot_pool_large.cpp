// Source Engine: Initializes the 128-slot fixed engine pool free list and callback hooks.

#include "tier0/platform.h"
#include <utility>

struct PoolSlot
{
    u32 next;
    u8 data[0x32c];
};

struct SlotPool
{
    void (*callbackA)();
    void (*callbackB)();
    u32 head, mask, stride, capacity;
    PoolSlot* slots;
    u32 count;
};

extern SlotPool g_slotPool; // 0x166ef1fc0
extern "C" void sub_14043c220();
extern "C" void sub_14043c270();

template<size_t... I>
static DECOMP_FORCEINLINE void LinkSlots(PoolSlot* slots, std::index_sequence<I...>)
{
    int unused[] = { (slots[I].next = I + 1, 0)... };
}

// @decomp va=0x1402a0390 symbol=SlotPool_Init status=cleaned name=SlotPool_Init subsys=engine_core
extern "C" DECOMP_NOINLINE void SlotPool_Init(void*, PoolSlot* slots)
{
    g_slotPool.mask = 127;
    g_slotPool.callbackA = sub_14043c220;
    g_slotPool.callbackB = sub_14043c270;
    g_slotPool.head = 0;
    g_slotPool.count = 0;
    g_slotPool.stride = sizeof(PoolSlot);
    g_slotPool.capacity = 128;
    g_slotPool.slots = slots;
    LinkSlots(slots, std::make_index_sequence<128>{});
}
