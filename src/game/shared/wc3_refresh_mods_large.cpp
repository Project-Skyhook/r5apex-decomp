// Source Engine game/shared: RefreshWeaponMods implementation.
#include "tier0/platform.h"

extern "C" int* g_Globals_14D4EC368;
extern "C" void ResetMods_1410105E0(byte*);
extern "C" bool ApplyMods_140C76CE0(u32, void*, byte*, bool, bool, int);
extern "C" void Rebuild_14101B2D0(byte*);

// @decomp va=0x14101b6b0 symbol=RefreshWeaponMods_14101B6B0 status=cleaned name=RefreshWeaponMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RefreshWeaponMods_14101B6B0(byte* weapon)
{
    ResetMods_1410105E0(weapon);
    void* info = *reinterpret_cast<void**>(weapon + 0x15a8);
    int mode = g_Globals_14D4EC368[0x3c / 4];
    bool changed = ApplyMods_140C76CE0(*reinterpret_cast<u32*>(weapon + 0x157c),
        info, weapon + 0x17e0, mode == 3, mode == 2, 0);
    if (changed)
        Rebuild_14101B2D0(weapon);
    return changed;
}
