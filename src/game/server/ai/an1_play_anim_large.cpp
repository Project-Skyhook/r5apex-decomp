// Server AI on play animation.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity;
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

struct Handle
{
    unsigned handle;

    Entity* Get() const
    {
        if (handle == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[handle & 65535];
        if (entry.serial != (handle >> 16))
            return nullptr;
        return entry.entity;
    }

    Entity* Traverse() const
    {
        if (handle == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[handle & 65535];
        Entity* entity = entry.serial == (handle >> 16) ? entry.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct Entity
{
    struct Methods
    {
        void* slots[223];
        void (*FlagsChanged)(Entity*, unsigned*);
        void* pad[331 - 224];
        Inventory* (*GetInventory)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0xd8 - 0x5a];
    unsigned effects;
    byte pad3[0x234 - 0xdc];
    unsigned flags;
    byte pad4[0x310 - 0x238];
    Handle parent;
    byte pad5[0x3a4 - 0x314];
    int collisionGroup;
    byte pad6[0xdc0 - 0x3a8];
    bool animating;
    byte pad7[0x121c - 0xdc1];
    int activity;
    byte pad8[0x5a84 - 0x1220];
    int idealState;
    byte pad9[0x5cb1 - 0x5a88];
    bool animParentedOnPlay;

    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
};
}

// @decomp va=0x140eb9860 symbol=OnPlayAnimation_140EB9860 status=cleaned name=OnPlayAnimation subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnPlayAnimation_140EB9860(Entity* npc)
{
    if (npc->animating)
    {
        if (npc->idealState != 6 && npc->idealState != 7)
            npc->idealState = 6;
        if (npc->collisionGroup != 18 && npc->collisionGroup != 19)
        {
            npc->Changed();
            npc->collisionGroup = 18;
        }
        unsigned flags = npc->flags | 0x400;
        if (npc->flags != flags)
        {
            npc->methods->FlagsChanged(npc, &npc->flags);
            npc->flags = flags;
        }
    }
    Entity* weapon = npc->methods->GetInventory(npc)->active.Get();
    if (weapon && weapon->activity != 468)
    {
        weapon->Changed();
        weapon->activity = 468;
    }
    Entity* root = npc->parent.Get();
    if (root)
    {
        for (Entity* parent = root->parent.Traverse(); parent; parent = root->parent.Traverse())
            root = parent;
        if (static_cast<byte>(root->effects >> 7) & 1)
            npc->animParentedOnPlay = true;
    }
}
