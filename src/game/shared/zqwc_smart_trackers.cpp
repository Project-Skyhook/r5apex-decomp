// Shared weapons: SmartAmmo_GetNumTrackersOnEntity script binding.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* slots[118];
        Entity* (*TrackingTarget)(Entity*);
    }* methods;
};
struct Weapon
{
    byte reserved[0x1560];
    int count;
    unsigned targets[8];
    int trackers[8];
    float expire[8];
};
struct Globals
{
    byte reserved[16];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1409f8bd0 symbol=SmartAmmo_GetNumTrackersOnEntity_1409F8BD0 status=cleaned name=SmartAmmo_GetNumTrackersOnEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SmartAmmo_GetNumTrackersOnEntity_1409F8BD0(Weapon* weapon, Entity* entity)
{
    if (!weapon)
    {
        Warning_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no weapon given.\n");
        return 0;
    }
    if (!entity)
    {
        Warning_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    if (Entity* target = entity->methods->TrackingTarget(entity))
        entity = target;

    int count = 0;
    for (int i = 0; i < weapon->count; ++i)
    {
        if (Resolve(weapon->targets[i]) != entity)
            continue;
        if (g_Globals_14171F448->time > weapon->expire[i])
            continue;
        count += weapon->trackers[i];
    }
    return count;
}
