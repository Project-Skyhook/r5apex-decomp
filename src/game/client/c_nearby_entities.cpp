// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Entity;
struct Slot;
struct EntityList;
struct EntityMethods
{
    void* pad[8];
    const Vector* (*Origin)(Entity*);
    void* pad2[112];
    bool (*IsEligible)(Entity*);
};
struct Entity
{
    EntityMethods* methods;
    int id;
    byte pad[0x58 - 12];
    u8 flags;
    byte pad2[0x9e8 - 0x59];
    u64 mask;
};
struct SlotMethods { void* pad[6]; Entity* (*GetEntity)(Slot*); };
struct Slot { SlotMethods* methods; };
struct ListMethods { void* pad[5]; Slot* (*Find)(EntityList*, int*); };
struct EntityList { ListMethods* methods; };
extern "C" EntityList g_List_1421B3FA8;
struct Candidate { Entity* entity; float distanceSquared; };
struct Query
{
    void* methods;
    Entity* owner;
    Vector origin;
    float radius;
    Candidate matches[256];
    int count;
};
}

// @decomp va=0x140883dc0 symbol=CollectNearbyEntity_140883DC0 status=cleaned name=CollectNearbyEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int CollectNearbyEntity_140883DC0(Query* query, Entity* source)
{
    int id = source->id;
    Slot* slot = g_List_1421B3FA8.methods->Find(&g_List_1421B3FA8, &id);
    Entity* entity = slot ? slot->methods->GetEntity(slot) : nullptr;
    if (!entity || (entity->flags & 1) || !entity->methods->IsEligible(entity))
        return 0;
    if (!(entity->mask & query->owner->mask))
        return 0;

    const Vector& origin = *entity->methods->Origin(entity);
    float x = origin.x - query->origin.x;
    float y = origin.y - query->origin.y;
    float z = origin.z - query->origin.z;
    float distance = x * x + y * y + z * z;
    if (distance > query->radius * query->radius)
        return 0;
    query->matches[query->count].entity = entity;
    query->matches[query->count].distanceSquared = distance;
    return ++query->count >= 256;
}
