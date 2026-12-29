// Source Engine game/shared: Zipline_ShouldHitEntity implementation.
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[82];
        unsigned (*Flags)(Entity*);
        void* pad2[68];
        bool (*Ignore)(Entity*);
        void* pad3[26];
        void* (*Owner)(Entity*);
        void* pad4[4];
        bool (*IsSolid)(Entity*);
        bool (*IsObstacle)(Entity*);
    }* methods;
    byte reserved[0x4d0];
    int collisionGroup;
};
struct Handle
{
    struct Methods
    {
        void* slots[6];
        Entity* (*GetEntity)(Handle*);
    }* methods;
};
extern "C" bool ShouldHitEntity_1408AE4B0(void*, Handle*, int);
}

// @decomp va=0x140a0f700 symbol=Zipline_ShouldHitEntity_140A0F700 status=cleaned name=Zipline_ShouldHitEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Zipline_ShouldHitEntity_140A0F700(void* filter, Handle* handle, int mask)
{
    Entity* entity = handle->methods->GetEntity(handle);
    if (entity->methods->Ignore(entity))
        return false;
    if (entity->methods->Owner(entity))
        return false;
    if (entity->methods->IsObstacle(entity))
    {
        if (entity->collisionGroup == 21)
            return true;
        if (entity->methods->IsSolid(entity))
            return true;
        if ((entity->methods->Flags(entity) & 0x80000))
            return true;
    }
    return ShouldHitEntity_1408AE4B0(filter, handle, mask);
}
