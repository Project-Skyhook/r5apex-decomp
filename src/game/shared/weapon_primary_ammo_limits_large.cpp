// Source Engine: Client and server queries for weapon primary ammo maximum capacity.
#include "tier0/platform.h"

namespace WeaponAmmo
{
template<size_t Size>
struct Entry
{
    u8* owner;
    u32 serial;
    u8 padding[Size - 12];
};

extern "C" Entry<32> g_clientEntries_141F33F58[];
extern "C" Entry<48> g_serverEntries_14241F1A8[];
template<class T>
static FORCEINLINE T Read(u8* base, size_t offset)
{
    return *reinterpret_cast<T*>(base + offset);
}

template<size_t Size>
static FORCEINLINE u8* Resolve(Entry<Size>* entries, u32 handle)
{
    if (handle != 0xffffffff)
    {
        u32 index = u16(handle);
        if (entries[index].serial == handle >> 16)
            return entries[index].owner;
    }
    return nullptr;
}

extern "C" bool Validate_140A5A950(u8*, int, const char*);
extern "C" bool Validate_14101DD90(u8*, int, const char*);
}
using namespace WeaponAmmo;

// @decomp va=0x140a5a9f0 symbol=GetWeaponPrimaryAmmoCountMax_140A5A9F0 status=cleaned name=Client_GetWeaponPrimaryAmmoCountMax subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetWeaponPrimaryAmmoCountMax_140A5A9F0(u8* weapon, int type)
{
    if (!Validate_140A5A950(weapon, type, "GetWeaponPrimaryAmmoCountMax"))
        return 0;
    int result;
    if (!type)
    {
        int value = Read<int>(weapon, 0x1b5c);
        result = value > 0 ? value : 0;
    }
    else
    {
        u8* owner = Resolve(g_clientEntries_141F33F58, Read<u32>(weapon, 0x1300));
        result = Read<int>(owner, 0x219c);
    }
    return result;
}

// @decomp va=0x14101de20 symbol=GetWeaponPrimaryAmmoCountMax_14101DE20 status=cleaned name=Server_GetWeaponPrimaryAmmoCountMax subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetWeaponPrimaryAmmoCountMax_14101DE20(u8* weapon, int type)
{
    if (!Validate_14101DD90(weapon, type, "GetWeaponPrimaryAmmoCountMax"))
        return 0;
    int result;
    if (!type)
    {
        int value = Read<int>(weapon, 0x1acc);
        result = value > 0 ? value : 0;
    }
    else
    {
        u8* owner = Resolve(g_serverEntries_14241F1A8, Read<u32>(weapon, 0x11f0));
        result = Read<int>(owner, 0x5e70);
    }
    return result;
}
