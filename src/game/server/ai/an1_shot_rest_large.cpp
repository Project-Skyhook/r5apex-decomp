// Server AI limit shot rest.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad[0x2290];
    float maxDelay;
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
        void* pad[127];
        void* (*GetEnemy)(NPC*);
        void* pad2[331 - 128];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x5d38 - 8];
    float nextShot;
    byte pad2[0x5d4c - 0x5d3c];
    bool resting;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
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

// @decomp va=0x140e99c40 symbol=LimitShotRest_140E99C40 status=cleaned name=LimitShotRest subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void LimitShotRest_140E99C40(NPC* npc)
{
    if (npc->resting && npc->nextShot > gpGlobals_14D4EC368->curtime)
    {
        Weapon* weapon = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
        if (weapon && weapon->maxDelay > 0)
        {
            float limit = gpGlobals_14D4EC368->curtime + weapon->maxDelay;
            if (npc->nextShot > limit)
                npc->nextShot = limit;
        }
    }
}
