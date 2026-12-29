// Server AI check navigation entity.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};
struct Entity
{
    struct Methods
    {
        void* pad1[0x240 / sizeof(void*)];
        Entity* (*GetActor)(Entity*);
        void* pad2[(0xb48 - 0x248) / sizeof(void*)];
        float (*GetTolerance)(Entity*);
    }* methods;
    byte pad1[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector position;
};
extern "C" void UpdateAbsPosition_140D00790(Entity*);
extern "C" bool CheckNavigationPosition_140EFE6A0(void*, const Vector&, float, float);
}

// @decomp va=0x140efe7b0 symbol=CheckNavigationEntity_140EFE7B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckNavigationEntity_140EFE7B0(void* navigation, Entity* entity)
{
    Entity* actor = entity->methods->GetActor(entity);
    bool dirty = (entity->flags >> 11) & 1;
    if (actor)
    {
        if (dirty)
            UpdateAbsPosition_140D00790(entity);
        float toleranceY = actor->methods->GetTolerance(actor);
        float toleranceX = actor->methods->GetTolerance(actor);
        return CheckNavigationPosition_140EFE6A0(navigation, entity->position, toleranceX, toleranceY);
    }
    if (dirty)
        UpdateAbsPosition_140D00790(entity);
    return CheckNavigationPosition_140EFE6A0(navigation, entity->position, 1.0f, 1.0f);
}
