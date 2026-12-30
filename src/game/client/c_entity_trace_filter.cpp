#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Interface
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(Interface*);
    }* methods;
};
struct Entity
{
    byte reserved[0x10];
    Interface renderable;
    byte beforeFlags[0x394 - 0x18];
    u32 flags;
    byte beforeOwner[0x43c - 0x398];
    u32 owner;
    byte beforeGroup[0x452 - 0x440];
    u8 group;
    byte beforeSolid[0x484 - 0x453];
    u8 solid;
    byte beforeSurface[0x741 - 0x485];
    bool hasSurface;
    u16 surfaceIndex;
};
struct Query
{
    struct Methods
    {
        void* slots[6];
        Entity* (*GetEntity)(Query*);
    }* methods;
};
struct ModelInfo
{
    struct Methods
    {
        void* slots[12];
        int (*GetType)(ModelInfo*, void*);
    }* methods;
};
struct EntitySlot
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};
struct SurfaceInfo { u32 flags; byte pad[12]; };
extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" SurfaceInfo g_Surfaces_164352B64[];

static FORCEINLINE bool HasFlag18(u32 flags) { return (flags >> 18) & 1; }
static FORCEINLINE Entity* ResolveOwner(u32 handle)
{
    unsigned h;
    _addcarry_u32(0, handle, 0, &h);
    handle = h;
    if (handle == ~0u)
        return nullptr;
    const EntitySlot& slot = g_Entities_141F33F58[static_cast<u16>(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x1408ade40 symbol=ShouldIncludeClientEntity_1408ADE40 status=cleaned name=ShouldIncludeClientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldIncludeClientEntity_1408ADE40(Query* query, u32 mask)
{
    Entity* entity = query->methods->GetEntity(query);
    if (!entity)
        return true;
    if (HasFlag18(entity->flags))
        return false;
    const u8 solid = entity->solid;
    if (solid == 5)
        return true;
    void* model = entity->renderable.methods->GetModel(&entity->renderable);
    ModelInfo* manager = g_ModelInfo_14D413E20;
    const int type = manager->methods->GetType(manager, model);
    if (type != 1 && solid != 1 && solid != 6 && !(mask & (1u << 25)))
        return false;
    if (!(mask & 0x60000802u))
    {
        u16 index;
        if (entity->hasSurface && entity->surfaceIndex != 0xffffu)
            index = entity->surfaceIndex;
        else
        {
            const Entity* owner = ResolveOwner(entity->owner);
            if (!owner || !owner->hasSurface || owner->surfaceIndex == 0xffffu)
                return false;
            index = owner->surfaceIndex;
        }
        if ((g_Surfaces_164352B64[index].flags & 0x18) == 0x10)
            return false;
    }
    return (mask & (1u << 14)) || entity->group != 8;
}
