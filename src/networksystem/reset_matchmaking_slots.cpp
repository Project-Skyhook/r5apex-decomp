// @decomp-ltcg
#include "networksystem/matchmaking_search.h"

namespace
{
struct Slot
{
    byte active;
    byte dirty;
    byte reserved[0xed0e];
    u32 searchHandle;
    byte tail[0xb2c];
};
static_assert(sizeof(Slot) == 0xf840, "Matchmaking slot stride");
extern "C" Slot g_DiscSlots_162C612E8[0x82];

static DECOMP_NOINLINE void Matchmaking_AbortSearchHandle_14032A670(u32 handle)
{
    Matchmaking::AbortSearch(handle);
}
}

// @decomp va=0x1402498b0 size=62 symbol=ResetMatchmakingSearchSlots_1402498B0 status=cleaned name=ResetMatchmakingSearchSlots subsys=network
extern "C" DECOMP_NOINLINE void ResetMatchmakingSearchSlots_1402498B0()
{
    Slot* slot = g_DiscSlots_162C612E8;
    for (s64 remaining = 0x82; remaining; --remaining, ++slot)
    {
        if (slot->active)
        {
            const u32 handle = slot->searchHandle;
            slot->dirty = 1;
            Matchmaking_AbortSearchHandle_14032A670(handle);
            slot->active = 0;
        }
    }
}
