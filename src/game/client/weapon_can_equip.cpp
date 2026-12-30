// @decomp-flags /d2SSAOptimizer-
#include "game/shared/weapon_equip.h"
#include "weapon_slot_selection.h"

using namespace ClientWeaponSlots;

extern "C" Weapon* Current_1407CF7C0(Player*, int);
extern "C" bool HasWeapon_1407CE580(Inventory*, Weapon*);

// @decomp va=0x1407ce880 symbol=CanEquip_1407CE880 status=cleaned name=CanEquip subsys=animation
extern "C" DECOMP_NOINLINE bool CanEquip_1407CE880(Player* self, Weapon* weapon, bool check)
{
    Player* player = self ? self->vtbl->GetPlayer(self) : nullptr;
    return WeaponEquip::CanEquip(self, player, weapon, check,
                                 Current_1407CF7C0, HasWeapon_1407CE580, Wpn_HasAmmo_140A5ABB0);
}
