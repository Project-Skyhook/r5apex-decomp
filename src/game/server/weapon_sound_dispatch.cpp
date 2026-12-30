#include "tier0/platform.h"

extern "C" void PlayEvent_141010310(u8* weapon, const char* first, const char* second, bool enabled);

// @decomp va=0x1410105b0 symbol=DispatchWeaponSound_1410105B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DispatchWeaponSound_1410105B0(u8* weapon, const char* first, const char* second)
{
    PlayEvent_141010310(weapon, first, second, true);
}
