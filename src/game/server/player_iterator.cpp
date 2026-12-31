#include "game/server/player_lookup.h"

namespace
{
struct CPlayerIterFunctor
{
    void* vtbl;
};
}

extern "C" void* g_iterVtbl_14154FED0;
extern "C" u32 g_iterCountA_165D2CB80;
extern "C" u32 g_iterCountB_165D2CB84;
extern "C" void ProcessItem_140E22790(u32 idx);

static FORCEINLINE void ForEachActivePlayer(CPlayerIterFunctor& functor)
{
    for (s32 i = 1; i <= ServerPlayers::gpGlobals_14D4EC368->maxClients; ++i)
    {
        u8* player = ServerPlayers::GetPlayerByIndex(i);
        if (!player || *reinterpret_cast<s32*>(player + 0x6300) == 2)
            continue;
        if ((player[0x230] & 1) != 0 || !player[0x6e39] || player[0x499] != 0)
            continue;
        if (!reinterpret_cast<bool (*)(CPlayerIterFunctor*, u8*)>(*reinterpret_cast<void**>(functor.vtbl))(&functor, player))
            break;
    }
}

// @decomp va=0x140e22f10 symbol=IterActivePlayersAndProcess_140E22F10 status=cleaned name=IterActivePlayersAndProcess subsys=server_and_world
extern "C" DECOMP_NOINLINE void IterActivePlayersAndProcess_140E22F10(void*)
{
    CPlayerIterFunctor functor;
    functor.vtbl = &g_iterVtbl_14154FED0;
    g_iterCountA_165D2CB80 = 0;

    ForEachActivePlayer(functor);

    for (u32 i = 0; i < g_iterCountB_165D2CB84; ++i)
        ProcessItem_140E22790(i);
}
