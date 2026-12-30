// @decomp-flags /favor:AMD64
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SlotTable
{
    volatile long count;
    volatile long freed;
    void* entries[65536];
};
extern "C" SlotTable g_Slots_167F60940;
}

// @decomp va=0x14061c9d0 symbol=Slot_Update_14061C9D0 name=Slot_Update subsys=client_entities status=cleaned
extern "C" DECOMP_NOINLINE void Slot_Update_14061C9D0(u8* self)
{
    using IsActive = bool (*)(void*);
    const bool active = (*reinterpret_cast<IsActive*>(*reinterpret_cast<void***>(self))[0x688 / 8])(self);
    const u16 currentSlot = *reinterpret_cast<u16*>(self + 0x8d8);
    if (active)
    {
        if (currentSlot == 0xffff)
        {
            long slot = _InterlockedExchangeAdd(&g_Slots_167F60940.count, 1);
            u64 position;
            _addcarry_u64(0, s64(slot), 0, &position);
            auto* table = reinterpret_cast<SlotTable*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&g_Slots_167F60940))));
            table->entries[position] = self;
            *reinterpret_cast<u16*>(self + 0x8d8) = static_cast<u16>(slot);
        }
        return;
    }
    if (currentSlot != 0xffff)
    {
        g_Slots_167F60940.entries[currentSlot] = 0;
        _InterlockedIncrement(&g_Slots_167F60940.freed);
        *reinterpret_cast<u16*>(self + 0x8d8) = 0xffff;
    }
}
