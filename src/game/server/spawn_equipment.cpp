#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Vector { float x, y, z; };
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x78];
    ChangeList* changes;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Weapon
{
    byte pad[8];
    unsigned handle;
    byte pad2[0x40 - 12];
    byte network[0x18];
    short index;
    byte pad3[0xd8 - 0x5a];
    unsigned effects;
    byte pad4[0x328 - 0xdc];
    Collision collision;
    byte pad5[0x490 - 0x354];
    int health, maxHealth;
    byte pad6[0x15a8 - 0x498];
    void* data;
    char name[0x2750 - 0x15b0];
    unsigned offhand;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x9f0/8];
        void (*Equip)(NPC*, void*, byte, Weapon*, bool);
        void* pad[(0xa40 - 0x9f8)/8];
        void (*Select)(NPC*, int, Weapon*);
    }* methods;
    byte pad[0xc8 - 8];
    unsigned effects;
    byte pad2[0x230 - 0xcc];
    unsigned flags;
    byte pad3[0x450 - 0x234];
    Vector origin, angles;
    byte pad4[0x1688 - 0x468];
    byte inventory[0x5ec8 - 0x1688];
    const char* spawnEquipment[2];
    Weapon* grenadeWeapon;
    const char* grenadeWeaponName;
};
struct Grenade
{
    const char* name;
    unsigned handle;

    FORCEINLINE int HandleIndex() const
    {
        return handle == ~0u ? 65535 : int(handle & 65535);
    }
};
struct Entry
{
    Weapon* weapon;
    unsigned serial;
    byte pad[0x30 - 12];
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" const char* g_None_1657893E8;
extern "C" Grenade g_Grenades_165DB1610[5];
extern "C" long long g_Count_165DB1660;
extern "C" Vector g_Origin_167215060, g_Angles_167215070;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Weapon* CreateWeapon_140FEAFF0(const char*, void*, Vector*, Vector*, NPC*, bool, bool);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Remove_140E37010(void*);
extern "C" void AddEffects_140B59DB0(Weapon*, int);
extern "C" byte Slot_140CD7A90(NPC*, void*);
extern "C" void SetFlags_140B72A90(Collision*, unsigned);
extern "C" void Disable_140B75090(Collision*);
extern "C" void Refresh_140B74D70(Collision*);
}

// @decomp va=0x140e98b30 symbol=SpawnEquipment_140E98B30 status=cleaned name=SpawnEquipment subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SpawnEquipment_140E98B30(NPC* npc)
{
    for (long long i = 0; i < 2; ++i)
    {
        const char* name = npc->spawnEquipment[i];
        if (!name || !strcmp(name, "0"))
            continue;
        // Reading the origin and angles each checks whether the transform is dirty.
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        Weapon* weapon = CreateWeapon_140FEAFF0(name, nullptr, &npc->origin, &npc->angles, npc, false, false);
        if (!weapon)
            continue;
        if (weapon->offhand - 1 <= 4)
        {
            Warning_1408DDB70("Can't use offhand weapon %s as main weapon\n", weapon->name);
            Remove_140E37010(weapon->network);
            continue;
        }
        if (npc->effects & 0x10)
            AddEffects_140B59DB0(weapon, 0x10);
        byte slot = Slot_140CD7A90(npc, weapon->data);
        npc->methods->Equip(npc, npc->inventory, slot, weapon, true);
        if (!i)
            npc->methods->Select(npc, 0, weapon);
    }

    const char* name = npc->grenadeWeaponName;
    if (!name || !*name || name == g_None_1657893E8)
        return;

    for (long long i = 0; i < g_Count_165DB1660; ++i)
    {
        Grenade& cached = g_Grenades_165DB1610[i];
        if (name == cached.name)
        {
            Weapon* weapon = nullptr;
            if (cached.handle != ~0u)
            {
                Entry& entry = g_Entities_14241F1A8[cached.HandleIndex()];
                if (entry.serial == cached.handle >> 16)
                    weapon = entry.weapon;
            }
            npc->grenadeWeapon = weapon;
            return;
        }
    }
    if (g_Count_165DB1660 >= 5)
        return;

    Weapon* weapon = CreateWeapon_140FEAFF0(name, nullptr, &g_Origin_167215060, &g_Angles_167215070, nullptr, true, false);
    if (!weapon)
        return;
    if (weapon->offhand - 1 <= 4)
    {
        SetFlags_140B72A90(&weapon->collision, weapon->collision.flags | 0x4000);
        Disable_140B75090(&weapon->collision);
        Refresh_140B74D70(&weapon->collision);
        AddEffects_140B59DB0(weapon, 0x20);
        weapon->health = weapon->maxHealth = 0;
        _ReadWriteBarrier();
        unsigned effects = weapon->effects | 0x40;
        if (weapon->effects != effects)
        {
            if (weapon->index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[weapon->index], 0x200);
            weapon->effects = effects;
        }
        const char* key = npc->grenadeWeaponName;
        npc->grenadeWeapon = weapon;
        u64 index;
        _addcarry_u64(0, g_Count_165DB1660, 0, &index);
        u64 next;
        _addcarry_u64(0, index, 1, &next);
        const unsigned handle = weapon->handle;
        g_Grenades_165DB1610[index].name = key;
        g_Grenades_165DB1610[index].handle = handle;
        g_Count_165DB1660 = next;
    }
    else
        Remove_140E37010(weapon->network);
}
