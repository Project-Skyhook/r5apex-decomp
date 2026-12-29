// Source Engine particles and server entity flag helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DirtyTable
{
    u8           pad_00[0x40];
    volatile s16 flags[65536];
};

struct GlobalVars
{
    u8          pad_00[0x78];
    DirtyTable* world78;
};

struct BaseEnt
{
    u8  pad_00[0x58];
    s16 edictIdx58;
    u8  pad_5a[0x6e];
    u32 flagsC8;
};
} // namespace

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
void __fastcall sub_140d649b0(BaseEnt* ent);
}

// @decomp va=0x140b388f0 symbol=sub_140b388f0 status=cleaned name=sub_140b388f0 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b388f0(BaseEnt* entity, u32 mask)
{
    BaseEnt* savedEntity = entity;
    const u32 flags = entity->flagsC8;
    if (mask & flags)
    {
        _ReadWriteBarrier();
        const u32 cleared = flags & ~mask;
        if (flags != (flags & ~mask))
        {
            const s16 index = entity->edictIdx58;
            if (index != -1)
                _InterlockedOr16(&g_pGlobals_14d4ec368->world78->flags[index], 0x200);
            savedEntity->flagsC8 = cleared;
        }
    }
    if (static_cast<u8>(mask) & 0x20)
    {
        _InterlockedAnd16(&g_pGlobals_14d4ec368->world78->flags[entity->edictIdx58], ~0x40);
        sub_140d649b0(savedEntity);
    }
}
