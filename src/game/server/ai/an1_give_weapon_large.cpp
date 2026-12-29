// Server AI on give weapon.
#include "tier0/platform.h"

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Weapon
{
    byte pad[0x31c];
    bool hidden;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct NPC
{
    struct Methods
    {
        void* slots[328];
        void (*SwitchWeapon)(NPC*, int, Weapon*);
        void* pad[2];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x6300 - 8];
    Output onGiveWeapon;
};
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void SetActive_141008170(Weapon*, bool);
extern "C" void Holster_141001550(Weapon*);
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    Entry& entry = g_Entities_14241F1A8[index];
    unsigned serial = handle >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}
}

// @decomp va=0x140e93830 symbol=OnGiveWeapon_140E93830 status=cleaned name=OnGiveWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnGiveWeapon_140E93830(NPC* npc, Weapon* weapon)
{
    if (!weapon)
        return;
    Weapon* active = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
    if (active)
    {
        if (weapon != active)
        {
            SetActive_141008170(weapon, false);
            Holster_141001550(weapon);
        }
    }
    else
    {
        npc->methods->SwitchWeapon(npc, 0, weapon);
        weapon->hidden = true;
    }
    Variant value;
    Fire_140D0D140(&npc->onGiveWeapon, value, npc, npc, 0.0f);
}
