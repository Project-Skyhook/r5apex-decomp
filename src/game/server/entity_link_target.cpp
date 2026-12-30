// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;

struct PlayerSlot
{
    Entity* entity;
    u32 serial;
    byte gap[0x24];
};

struct World
{
    byte pad[0xb80];
    u32 pages[64];
    int count;
    u32 head;
};

struct LinkPage
{
    byte pad[0xb14];
    u32 links[256];
};

extern "C" World* g_world_14D4ECEF8;
extern "C" PlayerSlot g_entries_14241F1A8[];
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void LinkToEntity_140D0A240(Entity*, Entity*);

static FORCEINLINE bool HasFreeLink(World* world)
{
    if (world->count < 64)
        return true;
    u32 id = world->head;
    if (id == 0x3fff)
        return false;
    unsigned index;
    _addcarry_u32(0, u8(id), 0, &index);
    u32 handle = world->pages[id >> 8];
    if (handle == ~0u)
        return false;
    PlayerSlot& slot = g_entries_14241F1A8[u16(handle)];
    if (slot.serial != handle >> 16 || !slot.entity)
        return false;
    auto* page = reinterpret_cast<LinkPage*>(slot.entity);
    return page->links[index] != 0x3fff;
}
}

// @decomp va=0x140d0a180 size=148 symbol=LinkToEnt_140D0A180 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkToEnt_140D0A180(Entity* selfInput, Entity* otherInput)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    Entity* self = reinterpret_cast<Entity*>(selfBits);
    u64 otherBits;
    _addcarry_u64(0, reinterpret_cast<u64>(otherInput), 0, &otherBits);
    Entity* other = reinterpret_cast<Entity*>(otherBits);
    if (!other)
    {
        DevWarning_8ddb70("LinkToEnt: Argument given is not an entity\n");
        return;
    }
    if (!HasFreeLink(g_world_14D4ECEF8))
    {
        DevWarning_8ddb70("Maximum number of entity links reached (only %d allowed). See log for the entity link usage report.\n", 8191);
        return;
    }
    _ReadWriteBarrier();
    LinkToEntity_140D0A240(self, other);
}
