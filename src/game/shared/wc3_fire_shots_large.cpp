// Source Engine game/shared: FireWeaponShots implementation.
#include "tier0/platform.h"

struct Vector { float x, y, z; };
extern "C" void GenerateDirections_141014F20(byte*, const Vector*, const Vector*, float, Vector*);
extern "C" void EmitFire_141010FC0(byte*, float, float, bool);
extern "C" void* GetOwner_140B618B0(byte*);
extern "C" void FireBullet_141014A00(byte*, const Vector*, const Vector*, float, bool, int, int, bool, int, bool, int);
extern "C" void LaunchProjectile_141011E30(byte*, const Vector*, const Vector*, int, int, bool, bool, bool, bool, bool, bool, bool);

// @decomp va=0x141015250 symbol=FireWeaponShots_141015250 status=cleaned name=FireWeaponShots subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FireWeaponShots_141015250(byte* weapon, const Vector* origin, const Vector* aim,
                                                        float scale, float spread, int damage, bool predicted)
{
    Vector directions[12];
    GenerateDirections_141014F20(weapon, origin, aim, spread, directions);
    EmitFire_141010FC0(weapon, weapon[0x1960] ? 300.f : 5000.f, 0.2f, true);
    for (int i = 0; i < *reinterpret_cast<int*>(weapon + 0x1ab0); ++i)
    {
        const Vector* dir = &directions[i];
        int type = *reinterpret_cast<int*>(weapon + 0x2770);
        if (type == 0)
        {
            FireBullet_141014A00(weapon, origin, dir, scale, true, damage, damage,
                                 GetOwner_140B618B0(weapon) != nullptr, 0, predicted, 0);
        }
        else if (type == 1)
        {
            LaunchProjectile_141011E30(weapon, origin, dir, 1, damage, false, predicted,
                                       false, false, false, false, false);
        }
    }
}
