#include "tier0/pointer_bits.h"
#include "game/shared/line_ray.h"

namespace
{
using LineTrace::Ray;

struct Query
{
    void* vtable;
    bool clear;
    const Vector* origin;
};
struct Handle
{
    void* vtable;
    int index;
};
struct Entity
{
    struct Methods
    {
        void* pad[2];
        void* (*Collideable)(Entity*);
        void* reserved[180];
        bool (*IsSolid)(Entity*);
    }* methods;
};
struct Unknown
{
    struct Methods
    {
        void* pad[6];
        Entity* (*GetEntity)(Unknown*);
    }* methods;
};
struct EntityList
{
    struct Methods
    {
        void* pad[5];
        Unknown* (*Lookup)(EntityList*, int*);
    }* methods;
};
struct alignas(16) Trace
{
    byte plane[52];
    unsigned contents;
    byte details[328];
};
struct EngineTrace
{
    struct Methods
    {
        void* pad[2];
        void (*ClipRayToCollideable)(EngineTrace*, const Ray&, unsigned, void*, Trace*);
    }* methods;
};

extern "C" EntityList g_Entities_1421B3FA8;
extern "C" EngineTrace* g_EngineTrace_14D413E80;
extern "C" void InitLineRay_1401D1EB0(Ray*, const Vector*, const Vector*);
}

// @decomp va=0x1409d5070 symbol=TestSolidEntity_1409D5070 status=cleaned name=TestSolidEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TestSolidEntity_1409D5070(Query* query, const Handle* handle)
{
    int id = handle->index;
    Unknown* object = g_Entities_1421B3FA8.methods->Lookup(&g_Entities_1421B3FA8, &id);
    Entity* entity = object ? object->methods->GetEntity(object) : nullptr;
    if (!entity || !entity->methods->IsSolid(entity))
        return 0;

    const unsigned mask = 0x200420B;
    alignas(16) Ray ray;
    Trace trace;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, query->origin, query->origin);
    auto* traceInterface = PointerOps::ThroughCarry(g_EngineTrace_14D413E80);
    auto* methods = entity->methods;
    auto* traceMethods = traceInterface->methods;
    traceMethods->ClipRayToCollideable(g_EngineTrace_14D413E80, ray, mask, methods->Collideable(entity), &trace);
    if (trace.contents & mask)
    {
        query->clear = false;
        return 1;
    }
    return 0;
}
