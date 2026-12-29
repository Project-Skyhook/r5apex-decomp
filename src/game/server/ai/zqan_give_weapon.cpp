// Server AI: gives a weapon to an NPC by name.
#include "decomp_types.h"

struct Weapon;

extern "C" Weapon* Give_140CD9740(u8*, void*, u8, const char*, bool, bool, bool, unsigned);
extern "C" void OnGiveWeapon_140E93830(u8*, Weapon*);

// @decomp va=0x140e937e0 symbol=AI_GiveWeaponByName_E937E0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_GiveWeaponByName_E937E0(u8* self, const char* name)
{
    Weapon* weapon = Give_140CD9740(self, self + 0x1688, 0xFE, !name ? "" : name, false, false, true, 0);
    OnGiveWeapon_140E93830(self, weapon);
}
