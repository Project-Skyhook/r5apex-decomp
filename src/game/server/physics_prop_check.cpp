// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace PhysicsPropCheck
{
struct PhysicsObject
{
    struct Methods
    {
        void* pad0[4];
        bool (*IsRestricted)(PhysicsObject*);
        void* pad28[2];
        bool (*IsMoveable)(PhysicsObject*);
        void* pad40[10];
        signed char (*GetFlags)(PhysicsObject*);
        void* pad98[7];
        float (*GetMass)(PhysicsObject*);
    }* methods;
};
struct BaseEntity
{
    struct Methods
    {
        void* pad0[183];
        int (*GetPhysicsObjects)(BaseEntity*, PhysicsObject**, int);
    }* methods;
    u8 pad8[768];
    u8 moveType;
    u8 pad309[47];
    Vector mins;
    Vector maxs;
};
struct PhysicsProp
{
    u8 pad0[1460];
    u32 flags;
};

static_assert(offsetof(BaseEntity, moveType) == 0x308, "Movement type");
static_assert(offsetof(BaseEntity, mins) == 0x338, "Collision bounds");
static_assert(offsetof(PhysicsProp, flags) == 0x5b4, "Prop flags");

extern "C" u8 g_BaseEntityType_142895798;
extern "C" u8 g_PhysicsPropType_1428958D0;
extern "C" PhysicsProp* DynamicCast_14119FA5C(BaseEntity*, int, const void*, const void*, int);
}

// @decomp va=0x140beef90 symbol=CanMovePhysicsProp_140BEEF90 status=cleaned name=CanMovePhysicsProp subsys=particles
extern "C" bool CanMovePhysicsProp_140BEEF90(PhysicsPropCheck::BaseEntity* entity, float maxMass, float maxSize)
{
    using namespace PhysicsPropCheck;
    if (!entity)
        return false;
    if (entity->moveType != 7)
        return false;
    constexpr int maxObjects = 1024;
    PhysicsObject* objects[maxObjects];
    const int count = entity->methods->GetPhysicsObjects(entity, objects, maxObjects);
    if (!count)
        return false;

    bool fixed = false;
    float mass = 0.0f;
    const s64 limit = count;
    if (limit > 0)
    {
        _ReadBarrier();
        for (s64 i = 0; i < limit; ++i)
        {
            mass += objects[i]->methods->GetMass(objects[i]);
            if (!objects[i]->methods->IsMoveable(objects[i]))
                fixed = true;
            if (objects[i]->methods->GetFlags(objects[i]) < 0 || objects[i]->methods->IsRestricted(objects[i]))
                return false;
        }
    }
    if (maxMass > 0.0f && mass > maxMass)
        return false;
    // Fixed parts require the physics prop's explicit pickup override.
    if (fixed)
    {
        const auto* prop = DynamicCast_14119FA5C(entity, 0, &g_BaseEntityType_142895798, &g_PhysicsPropType_1428958D0, 0);
        if (!prop || !(static_cast<u8>(prop->flags >> 6) & 1))
            return false;
    }

    if (maxSize > 0.0f)
    {
        const float x = entity->maxs.x - entity->mins.x;
        _ReadBarrier();
        const float y = entity->maxs.y - entity->mins.y;
        const float z = entity->maxs.z - entity->mins.z;
        _ReadBarrier();
        if (x > maxSize || y > maxSize || z > maxSize)
            return false;
    }
    return true;
}
