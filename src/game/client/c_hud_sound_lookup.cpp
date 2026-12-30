#include "tier0/platform.h"

namespace
{
struct Sound { int pad; u16 next; byte gap[6]; u32 id; byte tail[56]; };
struct SoundList { byte pad[0xadc]; Sound entries[2304]; byte reserved[128]; u16 buckets[2048]; };
extern "C" SoundList g_Sounds_1655B9600;
static_assert(offsetof(SoundList, buckets) == 0x2935c, "Bucket offset");
}

// @decomp va=0x1409520d0 symbol=FindHudSound_1409520D0 status=cleaned name=FindHudSound subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 FindHudSound_1409520D0(u32 id)
{
    u32 x = (id ^ (id >> 16)) * 0x45d9f3bu;
    x = (x ^ (x >> 16)) * 0x45d9f3bu;
    size_t index = (size_t(x) ^ (size_t(x) >> 16)) & 0x7ff;
    u16 current = g_Sounds_1655B9600.buckets[index];
    for (;;)
    {
        Sound* sound = current ? &g_Sounds_1655B9600.entries[current] : nullptr;
        if (!sound || sound->id == id)
            return current;
        current = sound->next;
    }
}
