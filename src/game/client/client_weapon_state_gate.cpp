#include "tier0/platform.h"

namespace
{
struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[20];
};

extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" bool Anim_HasActivity51_140A42A10(u8*);
extern "C" void SetWeaponState_140A46260(u8*, int);
}

// @decomp va=0x140a42b40 size=144 symbol=ClientWeapon_CheckState_140A42B40 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CheckState_140A42B40(u8* weapon, bool allow14)
{
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    if (handle == ~0u)
        return false;
    if (g_ClientEntries_141F33F58[u16(handle)].serial != (handle >> 16))
        return false;
    u8* owner = g_ClientEntries_141F33F58[u16(handle)].entity;
    if (!owner)
        return false;
    using ToPlayer = u8* (*)(u8*);
    u8* player = reinterpret_cast<ToPlayer>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
    if (!player)
        return false;
    int state = *reinterpret_cast<int*>(weapon + 0x1344);
    if (state != 14)
    {
        if (state >= 15 && state <= 18)
        {
            SetWeaponState_140A46260(weapon, 26);
            return true;
        }
    }
    else if (allow14)
        Anim_HasActivity51_140A42A10(weapon);
    return false;
}
