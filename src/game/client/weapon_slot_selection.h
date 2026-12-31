#pragma once
#include "tier0/platform.h"
#include <stddef.h>

namespace ClientWeaponSlots
{
struct Weapon;

struct EntitySlot
{
    Weapon* ent;
    u32 serial;
    u8 pad0c[0x14];

    bool Matches(u32 handle) const
    {
        return serial == (handle >> 16);
    }
};
extern "C" EntitySlot g_entList_141F33F58[];

struct WeaponHandle
{
    u32 v;

    static FORCEINLINE Weapon* Resolve(u32 handle)
    {
        if (handle != ~0u)
        {
            const EntitySlot& entry = g_entList_141F33F58[u16(handle)];
            if (entry.Matches(handle))
                return entry.ent;
        }
        return nullptr;
    }

    FORCEINLINE Weapon* Get() const
    {
        if (v == ~0u)
            return nullptr;
        const EntitySlot* entry = &g_entList_141F33F58[u16(v)];
        return entry->Matches(v) ? entry->ent : nullptr;
    }
};

struct WeaponData { u8 pad00[0x264]; s32 category; };

struct Weapon
{
    u8 pad00[0x1348];
    u8 bReady;           // +0x1348
    u8 pad1349[0x36f];
    WeaponData* data;    // +0x16b8
    byte pad16c0[0x1a0d - 0x16c0];
    bool allowEmpty;
    byte pad1a0e[2];
    bool locked;
    byte pad1a11[0x2f];
    byte flags;
    byte pad1a41[0x27e0 - 0x1a41];
    u32 type;            // +0x27e0
};

struct Inventory
{
    byte reserved[8];
    WeaponHandle slots[9];
    WeaponHandle secondarySlots[6];
    WeaponHandle active[2];

    FORCEINLINE Weapon* GetWeapon(int index) const
    {
        if (static_cast<unsigned>(index) >= 9)
            return nullptr;
        return slots[index].Get();
    }
};

struct Player
{
    struct Vtable
    {
        void* pad0[170];
        Player* (*GetPlayer)(Player*);
        void* pad558[89];
        bool (*CanSwitchTo)(Player*, Weapon*, int);
        void* pad1[4];
        Inventory* (*GetInv)(Player*);
        Inventory* (*GetInvEx)(Player*);
    }* vtbl;
    byte pad08[0x16a8];
    Inventory inv;
    byte pad16fc[0x1a];
    u8 dirty[2];
    byte pad1718[0x2cac - 0x1718];
    unsigned flags;
};

static_assert(sizeof(EntitySlot) == 0x20, "Client entity slot size");
static_assert(offsetof(Player, inv) == 0x16b0, "Weapon inventory offset");
static_assert(offsetof(Player, dirty) == 0x1716, "Slot update flags offset");
static_assert(offsetof(Player, flags) == 0x2cac, "Player flags offset");
static_assert(offsetof(Weapon, type) == 0x27e0, "Weapon type offset");

extern "C" s32 Player_GetWeaponSlot_1407D0800(Player* self, Weapon* wpn);
extern "C" bool WpnInv_IsBlocked_1407CF1D0(Inventory* inv, Weapon* wpn);
extern "C" bool Wpn_HasAmmo_140A5ABB0(Weapon* wpn);
extern "C" void Inv_SetActiveWeapon_1407CFFD0(Player*, Weapon*);
}
