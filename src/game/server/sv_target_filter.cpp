#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[36];
};
extern "C" EntSlot g_entList_14241F1A8[];
extern "C" bool CheckPair_140BF2190(u8*, u8*);
extern "C" bool CheckPlayer_140BE4610(u8*, u8*);
extern "C" u8* GetWeapon_140B53310(u8*, int);
extern "C" bool CheckModel_140B7FEF0(u8*, u8*);
}

// @decomp va=0x140bf1f80 symbol=CanTargetEntity_140BF1F80 status=cleaned name=CanTargetEntity subsys=particles
extern "C" DECOMP_NOINLINE bool CanTargetEntity_140BF1F80(u8* player, u8* entity)
{
    using Query = bool (*)(u8*);
    using Player = u8* (*)(u8*);
    using Flags = u8 (*)(u8*);
    if (!entity || !(*reinterpret_cast<volatile u64*>(entity + 0xae8) & *reinterpret_cast<u64*>(player + 0xae8)))
        return false;
    if (!CheckPair_140BF2190(player, entity))
        return false;
    u8* target = (*reinterpret_cast<Player**>(entity))[0x250 / 8](entity);
    if (target)
    {
        if (!CheckPlayer_140BE4610(target, player))
            return false;
        u8* weapon = GetWeapon_140B53310(player, 0);
        if (!weapon)
        {
            u32 handle = *reinterpret_cast<u32*>(player + 0x16cc);
            if (handle != ~0u)
            {
                EntSlot& slot = g_entList_14241F1A8[u16(handle)];
                weapon = slot.serial == handle >> 16 ? slot.ent : nullptr;
            }
            else
                weapon = nullptr;
            _ReadWriteBarrier();
        }
        if (weapon && weapon[0x2620])
            return false;
    }
    if ((*reinterpret_cast<Query**>(entity))[0x398 / 8](entity) && !CheckModel_140B7FEF0(entity, player))
        return false;
    if ((*reinterpret_cast<Query**>(entity))[0x320 / 8](entity))
        return false;
    if ((*reinterpret_cast<Query**>(entity))[0x310 / 8](entity))
        return false;
    return ((*reinterpret_cast<Flags**>(entity))[0x100 / 8](entity) & 1) != 0;
}
