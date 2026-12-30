#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ModSys
{
    struct Methods
    {
        void* reserved[0x228 / 8];
        void (*Apply)(ModSys*, void*, s32, s32);
    }* methods;
};
extern "C" bool GetModBit_140701430(void*, s32, s32*);
extern "C" u32 GetWeaponMask_140A3D840(void*);
extern "C" ModSys g_ModSys_1422D0710;
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1407015f0 symbol=WeaponModCommand_Apply_1407015F0 status=cleaned name=WeaponModCommand_Apply subsys=client_entities
extern "C" DECOMP_NOINLINE void WeaponModCommand_Apply_1407015F0(void* weapon, int modIdx)
{
    if (weapon)
    {
        int index;
        {
            int bit;
            if (!GetModBit_140701430(weapon, modIdx, &bit))
                return;
            index = bit;
        }
        if (GetWeaponMask_140A3D840(weapon) & (1u << index))
            g_ModSys_1422D0710.methods->Apply(&g_ModSys_1422D0710, weapon, index, 1);
    }
    else
        Warning_1408DDB70("WeaponModCommand: invalid weapon entity.");
}

// @decomp va=0x140701580 symbol=WeaponModCommand_Remove_140701580 status=cleaned name=WeaponModCommand_Remove subsys=client_entities
extern "C" DECOMP_NOINLINE void WeaponModCommand_Remove_140701580(void* weapon, int modIdx)
{
    if (weapon)
    {
        int index;
        {
            int bit;
            if (!GetModBit_140701430(weapon, modIdx, &bit))
                return;
            index = bit;
        }
        if (!(GetWeaponMask_140A3D840(weapon) & (1u << index)))
            g_ModSys_1422D0710.methods->Apply(&g_ModSys_1422D0710, weapon, index, 0);
    }
    else
        Warning_1408DDB70("WeaponModCommand: invalid weapon entity.");
}
