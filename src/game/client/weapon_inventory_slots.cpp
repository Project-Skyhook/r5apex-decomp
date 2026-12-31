#include "game/client/weapon_slot_selection.h"

using namespace ClientWeaponSlots;

namespace
{
template<int Count>
static FORCEINLINE Weapon* ResolveSlot(const WeaponHandle* handles, s32 index)
{
    if (u32(index) >= Count)
        return nullptr;
    return handles[index].Get();
}

template<int Count>
static FORCEINLINE s32 FindSlot(const WeaponHandle* handles, Weapon* entity)
{
    for (s64 i = 0; i < Count; ++i)
    {
        auto weapon = ResolveSlot<Count>(handles, int(i));
        if (entity == weapon)
            return int(i);
    }
    return -1;
}
}

// @decomp va=0x1407d0740 symbol=FindSlot_1407D0740 status=cleaned name=FindWeaponSlot subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FindSlot_1407D0740(Inventory* self, Weapon* entity)
{
    return FindSlot<9>(self->slots, entity);
}

// @decomp va=0x1407d07a0 symbol=FindSlot_1407D07A0 status=cleaned name=FindWeaponSlot subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FindSlot_1407D07A0(Inventory* self, Weapon* entity)
{
    return FindSlot<6>(self->secondarySlots, entity);
}
