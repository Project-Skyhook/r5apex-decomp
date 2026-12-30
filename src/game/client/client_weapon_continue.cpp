// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entry
{
    byte* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" bool HasWeaponAmmo_140A5ABB0(byte*);
extern "C" bool CliWep_CheckFlagAndOwner_w3h(byte*);
extern "C" void* NextWeapon_140867A60(byte*, byte*, bool);
extern "C" bool SwitchTo_14085A810(byte*, int, void*);
extern "C" float Weapon_GetEffectiveCurTime_Cl_140a3e670(byte*);
extern "C" bool BeginReload_140A4BAB0(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

}

// @decomp va=0x140a56270 size=388 symbol=CanContinue_140A56270 status=cleaned name=CanContinue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanContinue_140A56270(byte* self, byte* player, bool checkTime, bool alternate, bool partial)
{
    if (checkTime && !(Field<float>(g_ClientGlobals_14171F448, 0x28) >= Field<float>(self, 0x1308)))
        goto rejected;
    if (self[0x1d19])
    {
        byte* owner = Resolve(Field<u32>(self, 0x1300));
        if (owner && (owner[0x98] & 8))
            goto rejected;
    }
    if (!HasWeaponAmmo_140A5ABB0(self))
    {
        if (!alternate)
            goto rejected;
        self[0x1641] = 0;
        if (!CliWep_CheckFlagAndOwner_w3h(self) || !NextWeapon_140867A60(player, self, false))
            goto rejected;
        if (!SwitchTo_14085A810(player, 0, NextWeapon_140867A60(player, self, true)))
            goto rejected;
        Field<float>(self, 0x1308) = Weapon_GetEffectiveCurTime_Cl_140a3e670(self) + .3f;
        self[0x1640] = 0;
        return true;
    }
    else
    {
        if (!self[0x26fc])
            goto rejected;
        int ammo = Field<int>(self, 0x1334);
        bool reload;
        if (self[0x1d1b] && ammo <= 0 && !(byte(Field<u32>(player, 0x2cac) >> 10) & 1))
            reload = true;
        else
            reload = false;
        if (partial && ammo < Field<int>(self, 0x1b6c))
            reload = true;
        if (Field<int>(self, 0x1b58) <= 0 || !reload || !BeginReload_140A4BAB0(self))
            goto rejected;
    }
    self[0x1640] = 0;
    return true;
rejected:
    return false;
}
