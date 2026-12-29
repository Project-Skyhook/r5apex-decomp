// Server network pair clear and player flag update helpers.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerStateUpdates
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<volatile u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

}
using namespace ServerStateUpdates;

// @decomp va=0x140c24bd0 symbol=ClearNetworkPair_140C24BD0 status=cleaned name=ClearNetworkPair subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearNetworkPair_140C24BD0(u8* entity)
{
    NetworkStateChanged(entity);
    *reinterpret_cast<volatile u32*>(entity + 0x1578) = 0;
    NetworkStateChanged(entity);
    *reinterpret_cast<volatile u32*>(entity + 0x157c) = 0;
}

// @decomp va=0x140dd5980 symbol=EnablePlayerFlag_140DD5980 status=cleaned name=EnablePlayerFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnablePlayerFlag_140DD5980(u8* player)
{
    NetworkStateChanged(player);
    *reinterpret_cast<u32*>(player + 0x6128) |= 0x100u;
    u8& state = player[0x6588];
    if (state != 0)
    {
        NetworkStateChanged(player);
        state = 0;
    }
}

// @decomp va=0x140dd59f0 symbol=EnablePlayerFlagWithState_140DD59F0 status=cleaned name=EnablePlayerFlagWithState subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnablePlayerFlagWithState_140DD59F0(u8* player)
{
    NetworkStateChanged(player);
    *reinterpret_cast<u32*>(player + 0x6128) |= 0x100u;
    u8& state = player[0x6588];
    if (state != 1)
    {
        NetworkStateChanged(player);
        state = 1;
    }
}

// @decomp va=0x140dd5a60 symbol=DisablePlayerFlag_140DD5A60 status=cleaned name=DisablePlayerFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisablePlayerFlag_140DD5A60(u8* player)
{
    NetworkStateChanged(player);
    *reinterpret_cast<u32*>(player + 0x6128) &= ~0x100u;
    u8& state = player[0x6588];
    if (state != 0)
    {
        NetworkStateChanged(player);
        state = 0;
    }
}
