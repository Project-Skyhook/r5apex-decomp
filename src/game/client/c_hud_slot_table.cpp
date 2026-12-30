#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct HudSlotEntry
{
    void* owner;
    u8 active;
    u8 pad[0x3f];
    int handle;
    int reserved;
    u64 value50, pad58, value60;
};
extern "C" HudSlotEntry g_HudSlotTable_1655FC628[];
extern "C" void ReleaseHudSlot_140439400(int);
}

// @decomp va=0x140959250 symbol=ClearHudSlots_140959250 status=cleaned name=ClearHudSlots subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearHudSlots_140959250()
{
    HudSlotEntry* e = g_HudSlotTable_1655FC628;
    for (size_t i = 0; i < 0x80; ++i, ++e)
    {
        if (e->owner)
        {
            e->owner = nullptr;
            e->active = 0;
            _ReadWriteBarrier();
            ReleaseHudSlot_140439400(e->handle);
            e->handle = -1;
            e->value50 = 0;
            e->value60 = 0;
        }
    }
}
