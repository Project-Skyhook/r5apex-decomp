// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "mathlib/vector.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const Vector& (*Origin)(Entity*);
        const Vector& (*Angles)(Entity*);
    }* methods;
    byte reserved[0x868];
    float matrix[3][4];
};
extern "C" Vector g_ZeroAngles_167215070;
extern "C" void UpdateTransform_14061F810(Entity*);

static FORCEINLINE float Transform(const float* row, const Vector& point)
{
    return row[1] * point.y + row[0] * point.x + row[2] * point.z + row[3];
}
}

// @decomp va=0x1405a9650 symbol=LocalToWorld_1405A9650 status=cleaned name=LocalToWorld subsys=physics
extern "C" DECOMP_NOINLINE void LocalToWorld_1405A9650(Entity* source, const Vector& point, Vector& out)
{
    Entity* entity = PointerOps::ThroughSimd(PointerOps::ThroughCarry(source));
    const Vector& angles = entity->methods->Angles(entity);
    if (g_ZeroAngles_167215070.x == angles.x && g_ZeroAngles_167215070.y == angles.y && g_ZeroAngles_167215070.z == angles.z)
    {
        const Vector& origin = entity->methods->Origin(entity);
        out.x = point.x + origin.x;
        out.y = point.y + origin.y;
        out.z = point.z + origin.z;
    }
    else
    {
        UpdateTransform_14061F810(entity);
        out.x = Transform(entity->matrix[0], point);
        out.y = Transform(entity->matrix[1], point);
        out.z = Transform(entity->matrix[2], point);
    }
}
