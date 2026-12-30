#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods { void* pad[178]; void* (*GetObject)(Entity*); }* methods;
    byte pad[0x58 - 8];
    byte state;
    byte gap[0x118 - 0x59];
    u32 parent;
    byte gap2[0x394 - 0x11c];
    u32 flags;
    byte gap3[0x452 - 0x398];
    byte mode;
    byte reserved[5];
    byte collision[0x520 - 0x458];
    bool active;
};
struct Collector { void* methods; Entity* entities[256]; int count; };
struct Handle { byte pad[8]; u32 value; };
struct Unknown { struct Methods { void* pad[6]; Entity* (*GetEntity)(Unknown*); }* methods; };
struct Registry { struct Methods { void* pad[5]; Unknown* (*Lookup)(Registry*, u32*); }* methods; };
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
extern "C" Registry g_Registry_1421B3FA8;
extern "C" Slot g_Slots_141F33F58[];
extern "C" int g_Visited_1696E9220;
extern "C" bool CheckCollision_1407F16F0(void*);
}

// @decomp va=0x14084f120 symbol=CollectEntityCandidate_14084F120 status=cleaned name=CollectEntityCandidate subsys=client_entities
extern "C" DECOMP_NOINLINE int CollectEntityCandidate_14084F120(Collector* self, const Handle* key)
{
    if (self->count >= 256)
        return 1;
    u32 handle = key->value;
    Unknown* object = g_Registry_1421B3FA8.methods->Lookup(&g_Registry_1421B3FA8, &handle);
    Entity* entity = object ? object->methods->GetEntity(object) : nullptr;
    if (!entity || !entity->active)
        return 0;
    ++g_Visited_1696E9220;
    u32 parent = entity->parent;
    if (parent != ~0u)
    {
        Slot& slot = g_Slots_141F33F58[u16(parent)];
        if (slot.serial == (parent >> 16) && slot.entity)
            return 0;
    }
    if (u8(entity->flags >> 7) & 1)
        return 0;
    if (CheckCollision_1407F16F0(entity->collision) && entity->mode != 7 && !entity->methods->GetObject(entity))
        return 0;
    if (entity->mode == 9 || (entity->state & 1))
        return 0;
    self->entities[self->count] = entity;
    ++self->count;
    return 0;
}
