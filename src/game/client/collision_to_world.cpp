#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const Vector* (*Origin)(Entity*);
    }* methods;
};
struct CollisionProperty
{
    void* methods;
    Entity* entity;
};
extern "C" bool Rotated_1407F16F0(CollisionProperty*);
extern "C" const matrix3x4_t* Transform_1407EF950(CollisionProperty*, matrix3x4_t*);

static FORCEINLINE float Component(const Vector& point, const float* row)
{
    return row[1] * point.y + row[0] * point.x + row[2] * point.z + row[3];
}
}

// @decomp va=0x1405a87a0 symbol=CollisionToWorld_1405A87A0 status=cleaned name=CollisionToWorld subsys=physics
extern "C" DECOMP_NOINLINE Vector* CollisionToWorld_1405A87A0(CollisionProperty* self, const Vector* local, Vector* world)
{
    if (!Rotated_1407F16F0(self))
    {
        auto origin = self->entity->methods->Origin(self->entity);
        world->x = local->x + origin->x;
        world->y = local->y + origin->y;
        world->z = local->z + origin->z;
    }
    else
    {
        matrix3x4_t matrix;
        auto transformInput = Transform_1407EF950(self, &matrix);
        u64 transformBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(transformInput)));
        decltype(transformInput) transform = reinterpret_cast<decltype(transformInput)>(transformBits);
        world->x = Component(*local, transform->m_flMatVal[0]);
        world->y = Component(*local, transform->m_flMatVal[1]);
        world->z = Component(*local, transform->m_flMatVal[2]);
    }
    return world;
}
