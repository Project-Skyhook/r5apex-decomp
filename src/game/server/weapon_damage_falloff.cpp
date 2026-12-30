// @decomp-flags /fp:precise
// Weapon damage falloff curve computation.
#include "tier0/platform.h"

struct DamageSourceVTable
{
    u8 _pad[1136];
    int (*GetDamageMode)(void* self);
};

// @decomp va=0x140c38490 symbol=CalcWeaponDamageFalloff status=cleaned name=CalcWeaponDamageFalloff subsys=server_and_world
extern "C" DECOMP_NOINLINE float CalcWeaponDamageFalloff(int mode, void* attacker, const u8* weapon, const u8* overrideProps, float dist)
{
    if (!weapon)
        return 1.0f;

    const u8* props = overrideProps ? overrideProps : (weapon + 4864);
    int dmgMode = attacker ? (*reinterpret_cast<DamageSourceVTable**>(attacker))->GetDamageMode(attacker) : 0;

    int nearDmg = -1;
    int farDmg = -1;
    int superFarDmg = -1;
    float nearDist = -1.0f;
    float farDist = -1.0f;
    float superFarDist = -1.0f;

    if (mode == 2)
    {
        superFarDist = *reinterpret_cast<const float*>(props + 2692);
        if (dmgMode == 1)
        {
            nearDmg = *reinterpret_cast<const int*>(props + 2700);
            farDmg = *reinterpret_cast<const int*>(props + 2708);
            superFarDmg = *reinterpret_cast<const int*>(props + 2716);
        }
        else
        {
            nearDmg = *reinterpret_cast<const int*>(props + 2696);
            farDmg = *reinterpret_cast<const int*>(props + 2704);
            superFarDmg = static_cast<int>(superFarDist);
        }
        nearDist = *reinterpret_cast<const float*>(props + 2684);
        farDist = *reinterpret_cast<const float*>(props + 2688);
    }

    if (dmgMode == 1)
    {
        if (nearDmg < 0)
            nearDmg = *reinterpret_cast<const int*>(props + 900);
        if (farDmg < 0)
            farDmg = *reinterpret_cast<const int*>(props + 908);
        if (superFarDmg < 0)
            superFarDmg = *reinterpret_cast<const int*>(props + 916);
    }

    if (nearDmg < 0)
        nearDmg = *reinterpret_cast<const int*>(props + 896);
    if (farDmg < 0)
        farDmg = *reinterpret_cast<const int*>(props + 904);
    if (superFarDmg < 0)
        superFarDmg = *reinterpret_cast<const int*>(props + 912);

    if (nearDist < 0.0f)
        nearDist = *reinterpret_cast<const float*>(props + 880);
    if (farDist < 0.0f)
        farDist = *reinterpret_cast<const float*>(props + 884);
    if (superFarDist < 0.0f)
        superFarDist = *reinterpret_cast<const float*>(props + 888);

    float falloffScale = *reinterpret_cast<const float*>(props + 892);


    int result;
    if (!*reinterpret_cast<const int*>(props + 3968))
    {
        if (dist <= nearDist)
        {
            result = nearDmg;
            goto done;
        }
        if (dist >= farDist)
        {
            if (superFarDmg < 0 || superFarDist < 0.0f)
                goto farDmgHit;
            if (dist >= superFarDist)
                goto superFarDmgHit;
            result = static_cast<int>(((dist - farDist) / (superFarDist - farDist))
                * static_cast<float>(superFarDmg - farDmg) + static_cast<float>(farDmg));
            goto done;
        }
        result = static_cast<int>(((dist - nearDist) / (farDist - nearDist))
            * static_cast<float>(farDmg - nearDmg) + static_cast<float>(nearDmg));
        goto done;
    }

    if (dist <= nearDist)
    {
        result = nearDmg;
        goto done;
    }
    if (dist >= farDist)
    {
        if (!(superFarDist < 0.0f))
        {
            if (dist > superFarDist)
            {
            superFarDmgHit:
                result = superFarDmg;
                goto done;
            }
            result = superFarDmg + static_cast<int>((static_cast<float>(farDmg - superFarDmg)
                * falloffScale) / ((dist - farDist) + falloffScale));
            goto done;
        }
    farDmgHit:
        result = farDmg;
        goto done;
    }
    result = farDmg + static_cast<int>((static_cast<float>(nearDmg - farDmg)
        * falloffScale) / ((dist - nearDist) + falloffScale));
done:
    return static_cast<float>(result);
}
