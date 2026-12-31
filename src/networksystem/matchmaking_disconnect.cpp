#include "matchmaking_search.h"

using namespace Matchmaking;

extern "C" {
static DECOMP_NOINLINE void Matchmaking_AbortSearchHandle_14032a670(u32 h)
{
    Matchmaking::AbortSearch(h);
}
}

struct MatchInfo { u8 opaque[0x108]; u64 key; u8 tail[0x1e0 - 0x110]; };
struct DiscSlot
{
    u8 active;
    u8 dirty;
    u8 reserved02[0x66];
    u8 visible;
    u8 reserved69[0x107];
    u64 key;
    u8 reserved178[0xeb98];
    u32 searchHandle;
    u8 reservedED14[0xb2c];
};
extern "C" DiscSlot g_DiscSlots_162c612e8[0x82];
extern "C" void FillMatchInfo_140247d60(MatchInfo*, ServerClient*);

// @decomp va=0x1403159d0 size=162 symbol=DisconnectMatchmakingClient_1403159d0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void DisconnectMatchmakingClient_1403159d0(void*, s32, short edictIdx)
{
    auto* client = static_cast<u16>(edictIdx - 1) >= 0x80u
        ? nullptr
        : &g_ServerClients_16073b200[edictIdx - 1];
    MatchInfo info;
    FillMatchInfo_140247d60(&info, client);
    auto* slot = g_DiscSlots_162c612e8;
    for (s64 i = 0; i != 0x82; ++i, ++slot)
    {
        if (slot->active && slot->visible && slot->key == info.key)
        {
            const u32 handle = slot->searchHandle;
            slot->dirty = 1;
            Matchmaking_AbortSearchHandle_14032a670(handle);
            slot->active = 0;
        }
    }
}
