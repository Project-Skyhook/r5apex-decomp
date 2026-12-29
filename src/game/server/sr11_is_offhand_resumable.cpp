// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

extern "C" bool sub_140FEAB90(void* weapon);
extern "C" f32 retail_CWeaponX_TimeUntilReadyToFire_1007F00(void* weapon);

// @decomp va=0x141002f40 symbol=IsOffhandInInteruptResumeableState status=cleaned name=IsOffhandInInteruptResumeableState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IsOffhandInInteruptResumeableState(u8* weapon)
{
    if (*reinterpret_cast<s32*>(weapon + 10064) == 3)
    {
        s32 state = *reinterpret_cast<s32*>(weapon + 4660);
        if (state == 0)
            return true;
        if (state == 8)
            return true;
        if ((*reinterpret_cast<u8**>(weapon + 5544))[631] || !weapon[6768] || weapon[6769])
        {
            if (state == 3)
                return true;
        }
        if (state == 14 && retail_CWeaponX_TimeUntilReadyToFire_1007F00(weapon) <= 0.0f)
            return true;
    }
    else if (weapon[6775])
    {
        if (static_cast<u32>(*reinterpret_cast<s32*>(weapon + 4660) - 15) <= 3)
            return true;
    }
    else if (sub_140FEAB90(weapon))
    {
        return true;
    }
    return false;
}
