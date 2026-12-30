#pragma once
#include "tier0/platform.h"

namespace WeaponEquip
{
template<class Player, class Weapon, class Current, class HasWeapon, class HasAmmo>
static FORCEINLINE bool CanEquip(Player* self, Player* player, Weapon* weapon, bool checkAmmo,
                                 Current currentWeapon, HasWeapon hasWeapon, HasAmmo hasAmmo)
{
    if (player)
    {
        if (static_cast<byte>(player->flags >> 2) & 1)
            return false;
        const auto& first = self->inv.active[0];
        Weapon* active = first.Resolve(first.v);
        if (active && active->locked)
            return false;
        Weapon* current = currentWeapon(self, 0);
        if (current)
        {
            bool allowed = (current->flags & 12) && (static_cast<byte>(player->flags >> 14) & 1);
            if (current->locked && !(static_cast<byte>(player->flags >> 3) & 1) && !allowed)
                return false;
        }
    }
    if (!hasWeapon(&self->inv, weapon))
        return false;
    if (!weapon->bReady)
        return false;
    if (checkAmmo && !hasAmmo(weapon) && !weapon->allowEmpty)
        return false;
    return true;
}
}
