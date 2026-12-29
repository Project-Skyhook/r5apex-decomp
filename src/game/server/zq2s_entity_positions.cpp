#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

struct Entity
{
    u8 reserved[0x230];
    unsigned flags;
    u8 pad[0x3dc - 0x234];
    Vector velocity;
    u8 pad2[0x450 - 0x3e8];
    Vector origin;
};

struct Entry
{
    unsigned handle;
    Vector position;
    u8 reserved[12];
    bool fixed;
    bool predict;
};

struct List
{
    Entry* items;
    u8 reserved[16];
    int count;
};

struct Slot
{
    Entity* entity;
    unsigned serial;
    u8 reserved[36];
};

extern "C" Slot g_slots_14241F1A8[];
extern "C" List g_first_165C54D70, g_second_165C4EAA8;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void CalcAbsVelocity_140D00F10(Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140cb8340 symbol=UpdateEntityPositions_140CB8340 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateEntityPositions_140CB8340()
{
    List* lists[2];
    lists[0] = &g_first_165C54D70;
    lists[1] = &g_second_165C4EAA8;
    List** current = lists;
    for (size_t remaining = 2; remaining; ++current, --remaining)
    {
        List* list = *current;
        for (int i = 0; i < list->count; ++i)
        {
            Entry& entry = list->items[i];
            Entity* entity = Resolve(entry.handle);
            if (!entity)
            {
                if (list->count > 0)
                {
                    if (i != list->count - 1)
                        entry = *(list->items + list->count - 1);
                    --list->count;
                }
                --i;
                continue;
            }
            if (entry.fixed)
                continue;

            if ((u8(entity->flags >> 11) & 1))
                CalcAbsPosition_140D00790(entity);
            entry.position.x = entity->origin.x;
            entry.position.y = entity->origin.y;
            entry.position.z = entity->origin.z;
            _ReadWriteBarrier();
            if (entry.predict)
            {
                if ((u8(entity->flags >> 12) & 1))
                    CalcAbsVelocity_140D00F10(entity);
                const Vector& v = entity->velocity;
                Vector delta = { v.x, v.y, v.z };
                delta.x *= 0.4f;
                delta.y *= 0.4f;
                delta.z *= 0.4f;
                entry.position.x += delta.x;
                entry.position.y += delta.y;
                entry.position.z += delta.z;
            }
        }
    }
}
