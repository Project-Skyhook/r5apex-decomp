#include "tier0/platform.h"

namespace
{
struct Inventory
{
    byte reserved[0x44];
    unsigned handle;
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
        void* slots2[33];
        Entity* (*Target)(Entity*);
        void* slots3[14];
        int (*Category)(Entity*);
        void* slots4[188];
        Inventory* (*GetInventory)(Entity*);
    }* methods;
    byte pad[0x22ac - 8];
    float specialScale, playerScale, otherScale;
    byte pad2[0x6468 - 0x22b8];
    float scale;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" Entry g_Entities_14241F1A8[];
static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& e = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (e.serial == (handle >> 16))
        return e.entity;
    return nullptr;
}
}

// @decomp va=0x140ea2bd0 symbol=UpdateTargetScale_140EA2BD0 status=cleaned name=sub_140ea2bd0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateTargetScale_140EA2BD0(Entity* npc)
{
    Entity* target = npc->methods->Target(npc);
    Entity* weapon = Resolve(npc->methods->GetInventory(npc)->handle);
    if (target && weapon)
    {
        if (target->methods->Category(target) == 1)
            npc->scale = weapon->specialScale;
        else if (target->methods->IsPlayer(target))
            npc->scale = weapon->playerScale;
        else
            npc->scale = weapon->otherScale;
    }
    else
        npc->scale = 1.0f;
}
