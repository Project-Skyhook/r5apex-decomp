// Server collect hierarchy.
#include "tier0/platform.h"

namespace HierarchyList
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        int index = value == ~0u ? 65535 : int(value & 65535);
        const Entry& entry = g_Entries_14241F1A8[index];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Entity
{
    void** methods;
    Handle handle;
    char pad[0xe8 - 12];
    int local, inherited, total;
    char gap[0x234 - 0xf4];
    unsigned flags;
    char reserved[0x310 - 0x238];
    Handle parent, child, next;
};

struct EntityList
{
    Entity** data;
    s64 capacity;
    s64 growth;
    int size;
};
extern void Grow_1406B65D0(EntityList*, s64);
}
using namespace HierarchyList;

// @decomp va=0x140d657b0 symbol=CollectHierarchy status=cleaned name=CollectHierarchy subsys=server_and_world
extern "C" DECOMP_NOINLINE void CollectHierarchy(Entity* entity, EntityList* list)
{
    if (entity)
    {
        int index = list->size;
        s64 extra = s64(index + 1) - list->capacity;
        if (extra > 0)
            Grow_1406B65D0(list, extra);
        ++list->size;
        list->data[index] = entity;
        CollectHierarchy(entity->child.Get(), list);
        CollectHierarchy(entity->next.Get(), list);
        return;
    }
}
