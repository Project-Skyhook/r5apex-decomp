#include "tier0/platform.h"

namespace
{
struct WeaponState
{
    byte pad[0x1300];
    bool dirty;
};
struct Weapon
{
    byte base[8];
    u32 handle;
    byte pad[0x1434 - 12];
    int mode;
    byte pad2[0x16b8 - 0x1438];
    byte* settings;
    byte pad3[0x1b06 - 0x16c0];
    bool keepPrevious;
    byte padType[0x27e0 - 0x1b07];
    u32 type;
    byte padFlags[0x2806 - 0x27e4];
    u16 flags;
    byte pad4[0x29d4 - 0x2808];
    int value;
    byte pad5[0x2a80 - 0x29d8];
    WeaponState* state;
};
struct Inventory
{
    struct Methods
    {
        void* slots[151];
        bool (*IsLocal)(Inventory*);
        void* slots152[108];
        bool (*KeepPrevious)(Inventory*, u32);
    }* methods;
    byte pad[0xc0];
    u32 slot[2];
    bool dirty[2];
    byte pad2[0x16b8 - 0xd2];
    u32 weapons[15];
    byte pad3[0x173c - 0x16f4];
    int values[16];
    u32 active[2];
};
struct Entry
{
    Weapon* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_EntityList_141F33F58[];
extern "C" void NotifyWeaponChange_1407CEC00(Inventory*, u32, Weapon*, Weapon*);

static FORCEINLINE void MarkDirty(Weapon* weapon)
{
    if (weapon && weapon->state)
        weapon->state->dirty = true;
}

static FORCEINLINE Weapon* Resolve(const u32& handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    Entry& entry = g_EntityList_141F33F58[handle & 0xffff];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x1407cedc0 symbol=OnWeaponChange_1407CEDC0 status=cleaned name=OnWeaponChange subsys=client_entities
extern "C" void OnWeaponChange_1407CEDC0(Inventory* inv, u32 slot, Weapon* oldWeapon, Weapon* newWeapon)
{
    if (slot < 2)
    {
        inv->slot[slot] = -1;
        inv->dirty[slot] = true;
    }
    if (newWeapon)
    {
        int mode = newWeapon->mode;
        byte* settings = newWeapon->settings;
        if ((mode < 0 || !settings[static_cast<s64>(mode) * 256 + 0x581d8]) && !newWeapon->flags)
        {
            int index = *reinterpret_cast<int*>(settings + 0x284);
            newWeapon->value = inv->values[index];
        }
    }
    MarkDirty(oldWeapon);
    MarkDirty(newWeapon);
    for (int i = 0; i < 9; ++i)
        MarkDirty(Resolve(inv->weapons[i]));
    for (int i = 9; i < 15; ++i)
        MarkDirty(Resolve(inv->weapons[i]));
    NotifyWeaponChange_1407CEC00(inv, slot, oldWeapon, newWeapon);
}
