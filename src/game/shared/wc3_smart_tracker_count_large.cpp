// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SmartAmmoTrackerCount implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}

namespace
{
struct Trackers
{
    byte padding[0x1450];
    int count;
    u32 targets[8];
    int trackers[8];
    float expire[8];
};
}
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" float* g_Globals_14D4EC368;

// @decomp va=0x140fbb8d0 symbol=SmartAmmoTrackerCount_140FBB8D0 status=cleaned name=SmartAmmoTrackerCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SmartAmmoTrackerCount_140FBB8D0(const Trackers* self, Entity* entity)
{
    if (!self)
    {
        Error_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no weapon given.\n");
        return 0;
    }
    if (!entity)
    {
        Error_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    using GetTarget = Entity* (*)(Entity*);
    Entity* target = reinterpret_cast<GetTarget*>(entity->methods)[0x480 / 8](entity);
    if (target)
        entity = target;
    int total = 0;
    for (int i = 0; i < self->count; ++i)
    {
        if (Resolve(self->targets[i]) == entity && !(g_Globals_14D4EC368[4] > self->expire[i]))
            total += self->trackers[i];
    }
    return total;
}
