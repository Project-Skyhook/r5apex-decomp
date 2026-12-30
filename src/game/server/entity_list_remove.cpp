#include "tier0/platform.h"

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    u32 handle;
    u32 flags;
};

struct EntityList
{
    void* methods;
    u16 lookup[65536];
    EntityEntry* entries;
    byte gap[0x10];
    int count;
};
}

extern "C" void RemoveEntityIndex_140D369B0(EntityList*, int);

// @decomp va=0x140d36990 size=25 symbol=RemoveEntity_140D36990 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveEntity_140D36990(EntityList* list, const Entity* entity)
{
    u32 handle = entity->handle;
    RemoveEntityIndex_140D369B0(list, handle == ~0u ? 0xffff : (handle & 0xffff));
}

// @decomp va=0x140d369b0 size=115 symbol=RemoveEntityIndex_140D369B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveEntityIndex_140D369B0(EntityList* list, int index)
{
    int position = list->lookup[index];
    if (position == 0xffff)
        return;
    if (list->count > 0)
    {
        if (position != list->count - 1)
            list->entries[position] = list->entries[list->count - 1];
        --list->count;
    }
    list->lookup[index] = 0xffff;
    if (position < list->count)
        list->lookup[u16(list->entries[position].handle)] = u16(position);
}
