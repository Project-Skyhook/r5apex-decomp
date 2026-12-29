// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CanContinue implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}




extern "C" bool HasAmmo_14101DFA0(byte*);
extern "C" bool CanSwitch_141019100(byte*);
extern "C" byte* NextWeapon_140BF22E0(byte*, byte*, bool);
extern "C" bool SwitchTo_140BE39E0(byte*, int, byte*);
extern "C" bool Reload_14100DE00(byte*);

// @decomp va=0x1410191b0 symbol=CanContinue_1410191B0 status=cleaned name=CanContinue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanContinue_1410191B0(byte* self, byte* player, bool checkTime, bool alternate, bool partial)
{
    if (checkTime && !(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x11f8)))
        goto rejected;
    if (self[0x1c89])
    {
        byte* owner = Resolve(Field<u32>(self, 0x11f0));
        if (owner && (owner[0x234] & 8))
            goto rejected;
    }
    if (!HasAmmo_14101DFA0(self))
    {
        if (!alternate)
            goto rejected;
        if (self[0x1531])
        {
            Changed(self);
            self[0x1531] = 0;
        }
        if (!CanSwitch_141019100(self) || !NextWeapon_140BF22E0(player, self, false))
            goto rejected;
        if (!SwitchTo_140BE39E0(player, 0, NextWeapon_140BF22E0(player, self, true)))
            goto rejected;
        SetTime(self, 0x11f8, EffectiveTime_1410038B0(self) + .3f);
        if (self[0x1530])
        {
            Changed(self);
            self[0x1530] = 0;
        }
        return true;
    }
    else
    {
        if (!self[0x266c])
            goto rejected;
        int ammo = Field<int>(self, 0x1224);
        bool reload;
        if (self[0x1c8b] && ammo <= 0 && !(byte(Field<u32>(player, 0x6128) >> 10) & 1))
            reload = true;
        else
            reload = false;
        if (partial && ammo < Field<int>(self, 0x1adc))
            reload = true;
        if (Field<int>(self, 0x1ac8) <= 0 || !reload || !Reload_14100DE00(self))
            goto rejected;
    }
    if (self[0x1530])
    {
        Changed(self);
        self[0x1530] = 0;
    }
    return true;
rejected:
    return false;
}
