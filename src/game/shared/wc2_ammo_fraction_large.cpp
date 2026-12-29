// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: GetAmmoFraction implementation.
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad[0x1658];
    float regenStart;
    byte reserved[0x1b58 - 0x165c];
    int maxAmmo;
    byte padding[0x1ba0 - 0x1b5c];
    float regenRate;
};
struct Time
{
    byte pad[0x28];
    float current;
};
extern "C" Time* g_Time_14171F448;
extern "C" void GetWeapon_140A61020(void*, Weapon**, void**);
extern "C" float AmmoFraction_140A61230(Weapon*, void*);
extern "C" bool Regenerates_140A59AC0(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" unsigned Capacity_140A5A880(Weapon*, int);
}

// @decomp va=0x140a612e0 symbol=GetAmmoFraction_140A612E0 status=cleaned name=GetAmmoFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetAmmoFraction_140A612E0(void* context)
{
    Weapon* result;
    void* owner;
    GetWeapon_140A61020(context, &result, &owner);
    Weapon* weapon = result;
    if (!weapon)
        return 0;
    float fraction = AmmoFraction_140A61230(weapon, owner);
    float extra = 0;
    if (Regenerates_140A59AC0(weapon) && weapon->regenStart >= 0)
    {
        unsigned capacity = weapon->maxAmmo > 0 ? weapon->maxAmmo :
            Capacity_140A5A880(weapon, AmmoType_140A5A6A0(weapon));
        extra = (g_Time_14171F448->current - weapon->regenStart) * weapon->regenRate / capacity;
    }
    return extra + fraction;
}
