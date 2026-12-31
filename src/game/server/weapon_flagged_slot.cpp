#include "game/server/entity_handle_cast.h"

namespace
{
struct WeaponEntity
{
    u8 pad_0000[0x16b4];
    u32 flaggedSlotHandles[6];
};

struct FlaggedSlotEntity
{
    u8 pad_0000[0x2730];
    u8 isMarked;
};
}

// @decomp va=0x141020bf0 size=88 subsys=weapons_and_combat status=cleaned symbol=Wpn_FindFlaggedSlotEnt
extern "C" DECOMP_NOINLINE FlaggedSlotEntity* Wpn_FindFlaggedSlotEnt(WeaponEntity* self)
{
    for (s32 i = 0; i < 6; ++i)
    {
        if (static_cast<u32>(i) < 6u)
        {
            auto* entity = ServerHandles::ResolveByIndex<FlaggedSlotEntity>(self->flaggedSlotHandles[i]);
            if (entity && entity->isMarked)
                return entity;
        }
    }
    return nullptr;
}
