#pragma once
#include "tier0/platform.h"

extern "C" void DevWarning_8ddb70(const char*, ...);

namespace WeaponAmmo
{
template<bool (*HasPlayerOwner)(u8*)>
static FORCEINLINE bool ValidateAmmoSource(u8* weapon, u32 source, const char* name)
{
    if (source <= 1)
    {
        if (source == 1 && !HasPlayerOwner(weapon))
        {
            DevWarning_8ddb70("%s: Cannot use ammo pool with no player owner.", name);
            return false;
        }
        return true;
    }
    DevWarning_8ddb70("%s: Invalid ammo source input - %d", name, source);
    return false;
}
}
