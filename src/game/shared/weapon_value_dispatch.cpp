#include "tier0/platform.h"

extern "C" void SetWeaponValue_140FEA8A0(u8* entity, float value);

// @decomp va=0x14101bda0 symbol=DispatchWeaponValue status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DispatchWeaponValue(u8* entity, float value)
{
    SetWeaponValue_140FEA8A0(entity, value);
}
