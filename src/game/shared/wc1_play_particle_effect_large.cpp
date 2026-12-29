// Source Engine game/shared: PlayWeaponParticleEffect implementation.
#include "tier0/platform.h"

namespace
{
struct Weapon;
extern "C" __declspec(noalias) bool LookupWorldAttachment_140A00410(Weapon*, const char*, bool, int*);
extern "C" __declspec(noalias) bool LookupViewAttachment_140A00800(Weapon*, const char*, int*);
extern "C" bool PlayWeaponParticleEffectOnIdx_140A00B50(Weapon*, const char*, const char*, int, int, int, bool, bool, int);
}

// @decomp va=0x140a00a20 symbol=PlayWeaponParticleEffect_140A00A20 status=cleaned name=PlayWeaponParticleEffect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayWeaponParticleEffect_140A00A20(Weapon* weapon,
    const char* view, const char* world, const char* attachment, bool useOwner, bool persistent, int flags, int id)
{
    bool hasView = view && *view;
    bool hasWorld = world && *world;
    int worldIndex = -1;
    int viewIndex = -1;
    if (hasWorld && !LookupWorldAttachment_140A00410(weapon, attachment, useOwner, &worldIndex))
        world = nullptr;
    if (hasView && !LookupViewAttachment_140A00800(weapon, attachment, &viewIndex))
        view = nullptr;
    if (!world && !view)
        return false;
    return PlayWeaponParticleEffectOnIdx_140A00B50(weapon, view, world, viewIndex, worldIndex, flags, false, persistent, id);
}
