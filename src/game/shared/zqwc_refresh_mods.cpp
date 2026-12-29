// Shared weapons: resets and reapplies active weapon modifiers.
#include "tier0/platform.h"

extern "C" int* g_Globals_14171F448;
extern "C" void ResetMods_140A4D770(byte*);
extern "C" bool ApplyMods_1408E6440(u32, void*, byte*, bool, bool, int);
extern "C" void Rebuild_140A584F0(byte*);

// @decomp va=0x140a58780 symbol=RefreshWeaponMods_140A58780 status=cleaned name=RefreshWeaponMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RefreshWeaponMods_140A58780(byte* weapon)
{
    ResetMods_140A4D770(weapon);
    void* info = *reinterpret_cast<void**>(weapon + 0x16b8);
    int mode = g_Globals_14171F448[0x3c / 4];
    bool changed = ApplyMods_1408E6440(*reinterpret_cast<u32*>(weapon + 0x168c),
        info, weapon + 0x1870, mode == 3, mode == 2, 0);
    if (changed)
        Rebuild_140A584F0(weapon);
    return changed;
}
