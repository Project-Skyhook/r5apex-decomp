#include "weapon_slot_selection.h"

using namespace ClientWeaponSlots;

// @decomp va=0x1407d0240 symbol=Inv_CheckAndSelectSlot_1407D0240 status=cleaned name=Inv_CheckAndSelectSlot subsys=animation
extern "C" DECOMP_NOINLINE void Inv_CheckAndSelectSlot_1407D0240(Player* self, u32 slot)
{
    Inventory* gridEx = self->vtbl->GetInvEx(self);
    Weapon* cur = gridEx->active[slot].Get();
    if (!cur || cur->type - 1u > 4)
    {
        self->dirty[slot] = 0xff;
        return;
    }
    Inventory* grid = self->vtbl->GetInv(self);
    for (s64 i = 0; i < 9; ++i)
    {
        Weapon* w = grid->GetWeapon(static_cast<int>(i));
        if (w && w->type - 1u > 4 && w->data->category != 2)
        {
            if (!w->bReady)
                w->bReady = 1;
            break;
        }
    }
    Inv_SetActiveWeapon_1407CFFD0(self, grid->active[slot].Get());
}

// @decomp va=0x1407d08d0 symbol=Player_FindNextWeapon_1407D08D0 status=cleaned name=Player_FindNextWeapon subsys=animation
extern "C" DECOMP_NOINLINE Weapon* Player_FindNextWeapon_1407D08D0(
    Player* self, Weapon* cur, bool requireAmmo, s32 excludeSlot)
{
    if (!cur)
        return nullptr;
    s32 curSlot = Player_GetWeaponSlot_1407D0800(self, cur);
    for (s64 i = 0; i < 4; ++i)
    {
        s32 slot = static_cast<s32>((curSlot + i) % 4);
        if (slot == excludeSlot || slot == curSlot)
            continue;
        Weapon* w = self->inv.GetWeapon(slot);
        if (!w)
            continue;
        if (WpnInv_IsBlocked_1407CF1D0(&self->inv, w))
            continue;
        if (w->data->category == 2)
            continue;
        if (requireAmmo && !Wpn_HasAmmo_140A5ABB0(w))
            continue;
        if (self->vtbl->CanSwitchTo(self, w, 0))
            return w;
    }
    return nullptr;
}
