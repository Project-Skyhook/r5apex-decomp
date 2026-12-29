// Shared weapons: client/server weapon collision predicates and flag setters.
#include "tier0/platform.h"

extern "C" bool ClientState_CanCollide(void*, void*, int, unsigned);
extern "C" bool ServerState_CanCollide_140B5CB00(void*, void*, int, unsigned);
extern "C" void SetWeaponFlags_140B5D850(void*, int, int, int, void*, bool);
extern "C" void UpdateWeapon_140AA9BB0(void*, void*, int, int, void*, float);

// @decomp va=0x1409e7ca0 symbol=ClientWeapon_CanCollide status=cleaned name=ClientWeapon_CanCollide subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CanCollide(void* self, void* other, int group, unsigned mask)
{
    // Groups 6 and 8 differ by bit 1 after subtracting the lower bound.
    if (((unsigned(group) - 6) & ~2u) == 0 || group == 9 || group == 18 || unsigned(group) - 11 <= 1)
        return false;
    return ClientState_CanCollide(self, other, group, mask);
}

// @decomp va=0x140fadb70 symbol=ServerWeapon_CanCollide status=cleaned name=ServerWeapon_CanCollide subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_CanCollide(void* self, void* other, int group, unsigned mask)
{
    // Groups 6 and 8 differ by bit 1 after subtracting the lower bound.
    if (((unsigned(group) - 6) & ~2u) == 0 || group == 9 || group == 18 || unsigned(group) - 11 <= 1)
        return false;
    return ServerState_CanCollide_140B5CB00(self, other, group, mask);
}

// @decomp va=0x140fc4b80 symbol=Weapon_SetFlags status=cleaned name=Weapon_SetFlags subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_SetFlags(void* self, bool enabled)
{
    SetWeaponFlags_140B5D850(self, 2, 16, 0, nullptr, enabled);
    return true;
}

// @decomp va=0x140aa9ee0 symbol=Weapon_UpdateDefault status=cleaned name=Weapon_UpdateDefault subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_UpdateDefault(void*, void* arg, void* self)
{
    UpdateWeapon_140AA9BB0(self, arg, 1, 0, nullptr, 0.0f);
}
