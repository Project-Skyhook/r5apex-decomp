// Source Engine game/shared: SetWeaponCollision implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void SetFlags_140B72A90(byte*, int);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

// @decomp va=0x14101f1d0 symbol=SetWeaponCollision_14101F1D0 status=cleaned name=SetWeaponCollision subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponCollision_14101F1D0(byte* weapon)
{
    byte* collision = weapon + 0x328;
    SetFlags_140B72A90(collision, *reinterpret_cast<int*>(collision + 0x28) | 8);
    int& group = *reinterpret_cast<int*>(weapon + 0x3a4);
    if (group != 13)
    {
        MarkChanged(weapon);
        group = 13;
    }
    *reinterpret_cast<int*>(weapon + 0x29e0) = -1;
    *reinterpret_cast<void* volatile*>(weapon + 0x38) = nullptr;
}
