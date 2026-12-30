#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte reserved[0x34];
    s32 maxClients;
    byte reserved38[0x40];
    byte* edicts;
};

extern "C" Globals* gpGlobals_14D4EC368;
}

// @decomp va=0x140e372e0 size=57 status=cleaned symbol=GetPlayerByIndex_140E372E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* GetPlayerByIndex_140E372E0(s32 index)
{
    u8* player = nullptr;
    if (index > 0 && index <= gpGlobals_14D4EC368->maxClients)
    {
        s16 slot = s16(index);
        if (slot == -1)
            goto noPlayer;
        auto* players = reinterpret_cast<u8**>(gpGlobals_14D4EC368->edicts + 0x3c040);
        player = players[slot];
        if (!player || *reinterpret_cast<int*>(player + 0x6300) == 2)
            goto noPlayer;
    }
    return player;
noPlayer:
    return nullptr;
}
