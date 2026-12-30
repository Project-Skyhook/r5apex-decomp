// @decomp-flags /d2SSAOptimizer-
#include "game/shared/weapon_equip.h"
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad00[0x1238];
    bool bReady;
    byte pad1239[0x197d - 0x1239];
    bool allowEmpty;
    byte pad197e[2];
    bool locked;
    byte pad1981[0x2f];
    byte flags;
};
struct EntitySlot
{
    Weapon* ent;
    u32 serial;
    byte pad0c[0x24];
};
extern "C" EntitySlot g_Entities_14241F1A8[];

struct WeaponHandle
{
    u32 v;
    static FORCEINLINE Weapon* Resolve(u32 handle)
    {
        if (handle != ~0u)
        {
            const EntitySlot& entry = g_Entities_14241F1A8[u16(handle)];
            if (entry.serial == handle >> 16)
                return entry.ent;
        }
        return nullptr;
    }
};

struct Inventory
{
    byte reserved[0x44];
    WeaponHandle active[2];
};

struct Player
{
    struct Methods
    {
        void* pad0[93];
        bool (*IsPlayer)(Player*);
    }* vtbl;
    byte pad08[0x1688 - 8];
    Inventory inv;
    byte pad16d4[0x6128 - 0x16d4];
    u32 flags;
};
extern "C" bool Wpn_HasAmmo_14101DFA0(Weapon*);
extern "C" Weapon* Current_140B53440(Player*, int);
extern "C" bool HasWeapon_140B51F80(Inventory*, Weapon*);

}

// @decomp va=0x140b522d0 symbol=CanEquip_140B522D0 status=cleaned name=CanEquip subsys=particles
extern "C" DECOMP_NOINLINE bool CanEquip_140B522D0(Player* self, Weapon* weapon, bool check)
{
    Player* player = self && self->vtbl->IsPlayer(self) ? self : nullptr;
    return WeaponEquip::CanEquip(self, player, weapon, check,
                                 Current_140B53440, HasWeapon_140B51F80, Wpn_HasAmmo_14101DFA0);
}
