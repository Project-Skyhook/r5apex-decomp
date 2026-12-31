// @decomp-flags /O2
#include "tier0/platform.h"
#include "game/server/entity_handle_cast.h"

namespace
{
struct Weapon
{
    byte pad00[0x2f8];
    s32 slotKnown;
    s32 slot;
    byte pad300[0x10];
    u32 oldOwner;
    byte pad314[0xedc];
    u32 owner;
};
extern "C" void WeaponSetOwner_140CE6680(Weapon*, void*, int, int);
extern "C" void ConstrainWeapon_140FFC740(byte*);
}

// @decomp va=0x140ffc820 size=187 symbol=AssignWeaponOwner_140FFC820 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AssignWeaponOwner_140FFC820(Weapon* self, void* owner, s32 slot)
{
    void* previous = ServerHandles::ResolveEntity<void>(self->oldOwner);
    if (slot < 0)
    {
        slot = 0;
        if (self->slotKnown == slot)
            slot = self->slot;
    }
    WeaponSetOwner_140CE6680(self, owner, 0, slot);
    if (!ServerHandles::ResolveByIndex<void>(self->owner) && owner && owner != previous)
        ConstrainWeapon_140FFC740(reinterpret_cast<byte*>(self));
}
