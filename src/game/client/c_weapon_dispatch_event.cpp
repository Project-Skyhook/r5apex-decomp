#include "tier0/platform.h"

extern "C" bool WeaponHandlerA_140A515E0(void*, int32_t, void*);
extern "C" void WeaponHandlerB_1405F3D50(void*, void*, void*, int32_t, void*, void*, void*);

// @decomp va=0x140a5c260 size=121 symbol=ClientWeapon_Dispatch120_140A5C260 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_Dispatch120_140A5C260(void* __restrict self, void* unused, void* __restrict a3, void* __restrict a4, int32_t code, void* __restrict a6)
{
    if (WeaponHandlerA_140A515E0(self, code, a6))
        return true;
    if (code == 0x78)
    {
        WeaponHandlerB_1405F3D50(self, a3, a4, 0x78, a6, nullptr, nullptr);
        return true;
    }
    return false;
}
