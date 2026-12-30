#include "tier0/platform.h"

extern "C" void WeaponTouch_140FFC660(byte* weapon, byte* other);

// @decomp va=0x140ffc650 symbol=SetPickupTouch_140FFC650 status=cleaned name=SetPickupTouch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetPickupTouch_140FFC650(byte* weapon)
{
    using TouchCallback = void (*)(byte*, byte*);
    *reinterpret_cast<TouchCallback*>(weapon + 0x490) = WeaponTouch_140FFC660;
}
