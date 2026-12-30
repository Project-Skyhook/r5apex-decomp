#include "tier0/platform.h"

namespace
{
struct WeaponDef
{
    u8 pad[0x268];
    s32 ammoPoolType;
};

template<size_t OwnerOffset, size_t ClipGap>
struct WeaponAmmo
{
    u8 pad[OwnerOffset];
    u32 owner;
    u8 padOwner[0x30];
    s32 clip;
    s32 stockpile;
    s32 lifetimeShots;
    u8 padShots[0x334];
    s32 burstCount;
    u8 padBurst[0x40];
    WeaponDef* definition;
    u8 padDefinition[ClipGap];
    s32 maxClip;
    u8 padClip[0x10];
    s32 ammoPerShot;
    u8 singleBurstShot;
};

template<size_t AmmoOffset, size_t EntrySize>
struct AmmoEntry
{
    struct Player
    {
        u8 pad[AmmoOffset];
        s32 ammo[32];
    };

    Player* player;
    u32 serial;
    u8 pad[EntrySize - 12];
};

using ClientEntry = AmmoEntry<0x1ec8, 0x20>;
using ServerEntry = AmmoEntry<0x6b28, 0x30>;
using ClientWeapon = WeaponAmmo<0x1300, 0x498>;
using ServerWeapon = WeaponAmmo<0x11f0, 0x518>;

extern "C" ClientEntry g_ClientEntityList_141F33F58[];
extern "C" ServerEntry g_EntList_14241F1A8[];
extern "C" int Weapon_CheckPlayer_A5A6A0(u8*);
extern "C" int Weapon_CheckOwner(u8*);

template<class Weapon, class Entry>
static FORCEINLINE bool HasAmmoToFire(Weapon* self, Entry* entries, int (*usesPool)(u8*))
{
    if (!self->lifetimeShots)
        return false;

    s32 required;
    if (self->singleBurstShot && self->burstCount)
        required = 1;
    else
        required = self->ammoPerShot >= 0 ? self->ammoPerShot : 1;

    s64 inClip = self->maxClip > 0 ? self->clip : 0;
    s32 reserve;
    if (!usesPool(reinterpret_cast<u8*>(self)))
    {
        reserve = self->stockpile;
    }
    else
    {
        const u32& handle = self->owner;
        typename Entry::Player* owner = nullptr;
        if (handle != 0xffffffffu)
        {
            Entry* info = &entries[handle & 0xffffu];
            if (info->serial == (handle >> 16))
                owner = info->player;
        }
        reserve = owner->ammo[self->definition->ammoPoolType];
    }
    return static_cast<u32>(reserve + inClip) >= static_cast<u32>(required);
}
}

// @decomp va=0x140a5ad60 size=209 symbol=Weapon_HasAmmoToFire_140A5AD60 status=cleaned name=Weapon_HasAmmoToFire subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasAmmoToFire_140A5AD60(ClientWeapon* self)
{
    return HasAmmoToFire(self, g_ClientEntityList_141F33F58, Weapon_CheckPlayer_A5A6A0);
}

// @decomp va=0x14101e100 size=212 symbol=Weapon_HasAmmoToFire_14101E100 status=cleaned name=Weapon_HasAmmoToFire subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasAmmoToFire_14101E100(ServerWeapon* self)
{
    return HasAmmoToFire(self, g_EntList_14241F1A8, Weapon_CheckOwner);
}
