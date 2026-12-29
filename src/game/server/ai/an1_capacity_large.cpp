// Server AI should reload.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Weapon
{
    byte pad[0x1224];
    unsigned clip;
    byte pad2[0x1ac8 - 0x1228];
    int capacity;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    Weapon* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct NPC
{
    struct Methods
    {
        void* slots[331];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
};
extern "C" bool UsesClip_14101DFA0(Weapon*);
}

// @decomp va=0x140e89460 symbol=ShouldReload_140E89460 status=cleaned name=ShouldReload subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldReload_140E89460(NPC* npc, float fraction)
{
    Weapon* weapon = npc->methods->GetInventory(npc)->active.Get();
    if (!weapon || weapon->capacity <= 0)
        return false;
    if (!UsesClip_14101DFA0(weapon))
        return true;
    unsigned clip = weapon->clip;
    if (!clip)
        return true;
    unsigned capacity = weapon->capacity <= 0 ? 0 : weapon->capacity;
    unsigned needed = clip > capacity ? 0 : capacity - clip;
    if (needed && float(clip) < float(capacity) * fraction)
        return true;
    return false;
}
