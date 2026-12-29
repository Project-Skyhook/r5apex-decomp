// Source Engine: Shared client and server weapon ammo availability checks.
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
extern "C" int UseOwnerAmmo_140A5A6A0(u8*);
extern "C" int UseOwnerAmmo_14101DA20(u8*);

template<class T>
static FORCEINLINE T Read(u8* base, size_t offset)
{
    return *reinterpret_cast<T*>(base + offset);
}

template<bool Server>
static FORCEINLINE u32 Cost(u8* weapon)
{
    if (weapon[Server ? 0x1ae0 : 0x1b70] && Read<int>(weapon, Server ? 0x1564 : 0x1674))
        return 1;
    int cost = Read<int>(weapon, Server ? 0x1adc : 0x1b6c);
    return cost >= 0 ? cost : 1;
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

template<bool Server>
static FORCEINLINE u32 Reserve(u8* weapon)
{
    if (!(Server ? UseOwnerAmmo_14101DA20(weapon) : UseOwnerAmmo_140A5A6A0(weapon)))
        return Read<u32>(weapon, Server ? 0x1228 : 0x1338);
    u32 handle = Read<u32>(weapon, Server ? 0x11f0 : 0x1300);
    auto* owner = Server ? Resolve(g_serverEntries_14241F1A8, handle)
                         : Resolve(g_clientEntries_141F33F58, handle);
    auto* data = Read<u8*>(weapon, Server ? 0x15a8 : 0x16b8);
    int index = Read<int>(data, 0x268);
    return reinterpret_cast<u32*>(owner + (Server ? 0x6b28 : 0x1ec8))[index];
}
}
using namespace WeaponAmmo;

// @decomp va=0x140a5abb0 symbol=HasWeaponAmmo_140A5ABB0 status=cleaned name=Client_HasWeaponAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasWeaponAmmo_140A5ABB0(u8* weapon)
{
    if (!Read<int>(weapon, 0x133c))
        return false;
    if (Read<int>(weapon, 0x1b58) > 0 && Read<u32>(weapon, 0x1334) >= Cost<false>(weapon))
        return true;
    return Reserve<false>(weapon) != 0;
}

// @decomp va=0x140a5ac80 symbol=CanSpendWeaponAmmo_140A5AC80 status=cleaned name=Client_CanSpendWeaponAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanSpendWeaponAmmo_140A5AC80(u8* weapon)
{
    if (!Read<int>(weapon, 0x133c))
        return false;
    u32 cost = Cost<false>(weapon);
    if (Read<int>(weapon, 0x1b58) > 0)
        return Read<volatile u32>(weapon, 0x1334) >= cost;
    return Reserve<false>(weapon) >= cost;
}

// @decomp va=0x14101dfa0 symbol=HasWeaponAmmo_14101DFA0 status=cleaned name=Server_HasWeaponAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool HasWeaponAmmo_14101DFA0(u8* weapon)
{
    if (!Read<int>(weapon, 0x122c))
        return false;
    if (Read<int>(weapon, 0x1ac8) > 0 && Read<u32>(weapon, 0x1224) >= Cost<true>(weapon))
        return true;
    return Reserve<true>(weapon) != 0;
}
