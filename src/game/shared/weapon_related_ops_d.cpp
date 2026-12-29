// Source Engine: Initializes a weapon entity subclass vtable layout and sentinel handle.
#include "tier0/platform.h"

extern "C" void WeaponBase_Init_1406161B0(void*);
extern "C" u8 g_weaponTable_1414A99C8[];
extern "C" u8 g_weaponTable_1414B1990[];
extern "C" u8 g_weaponTable_1414ACEC0[];
extern "C" u8 g_weaponTable_1414B2048[];
extern "C" u8 g_weaponTable_1414AFDB0[];

// @decomp va=0x140a0e370 symbol=WeaponEntity_Init_140A0E370 status=cleaned name=WeaponEntity_Init subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* WeaponEntity_Init_140A0E370(u8* pThis)
{
    WeaponBase_Init_1406161B0(pThis);
    *(void* volatile*)(pThis) = g_weaponTable_1414A99C8;
    *(void* volatile*)(pThis + 0x10) = g_weaponTable_1414B1990;
    *(void* volatile*)(pThis + 0x18) = g_weaponTable_1414ACEC0;
    *(void* volatile*)(pThis + 0x20) = g_weaponTable_1414B2048;
    *(void* volatile*)(pThis + 0x28) = g_weaponTable_1414AFDB0;
    *(volatile u32*)(pThis + 0xA08) = 0xFFFFFFFFu;
    return pThis;
}
