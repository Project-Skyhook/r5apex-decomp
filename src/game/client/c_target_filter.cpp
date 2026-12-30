#include "game/client/entity_root_parent.h"

namespace
{
extern "C" bool CheckPair_140867910(u8*, u8*);
extern "C" bool CheckPlayer_14085B350(u8*, u8*);
extern "C" u8* GetWeapon_1407CF710(u8*, int);
extern "C" bool CheckModel_1407F8ED0(u8*, u8*);
}

// @decomp va=0x140867700 symbol=CanTargetEntity_140867700 status=cleaned name=CanTargetEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanTargetEntity_140867700(u8* player, u8* entity)
{
    using Query = bool (*)(u8*);
    using Player = u8* (*)(u8*);
    using Flags = u8 (*)(u8*);
    if (!entity || !(*reinterpret_cast<volatile u64*>(entity + 0x9e8) & *reinterpret_cast<u64*>(player + 0x9e8)))
        return false;
    if (!CheckPair_140867910(player, entity))
        return false;
    u8* target = (*reinterpret_cast<Player**>(entity))[0x608 / 8](entity);
    if (target)
    {
        if (!CheckPlayer_14085B350(target, player))
            return false;
        u8* weapon = GetWeapon_1407CF710(player, 0);
        if (!weapon)
        {
            u32 handle = *reinterpret_cast<u32*>(player + 0x16f4);
            if (handle != ~0u)
            {
                EntSlot& slot = g_entList_141f33f58[u16(handle)];
                weapon = slot.serial == handle >> 16 ? slot.ent : nullptr;
            }
            else
                weapon = nullptr;
            _ReadWriteBarrier();
        }
        if (weapon && weapon[0x26b0])
            return false;
    }
    u8* render = entity + 0x10;
    if ((*reinterpret_cast<Query**>(render))[0x160 / 8](render) && !CheckModel_1407F8ED0(entity, player))
        return false;
    if ((*reinterpret_cast<Query**>(entity))[0x4f0 / 8](entity))
        return false;
    if ((*reinterpret_cast<Query**>(entity))[0x4e0 / 8](entity))
        return false;
    return ((*reinterpret_cast<Flags**>(entity))[0x1f0 / 8](entity) & 1) != 0;
}
