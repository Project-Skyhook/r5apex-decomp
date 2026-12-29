// Server CBaseCombatCharacter helper: in view cone.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace CombatVision
{
struct Vector
{
    float x, y, z;
    FORCEINLINE float Dot(const Vector& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};
struct Entity;
struct Methods
{
    void* reserved[149];
    Vector* (*eyePosition)(Entity*, Vector*);
    void* gap[165];
    Vector* (*forward)(Entity*, Vector*);
};
struct Entity
{
    Methods* methods;
    byte pad[0x15f8 - 8];
    float fieldOfView;
};
}
using namespace CombatVision;

// @decomp va=0x140cd4840 symbol=InViewCone_140CD4840 status=cleaned name=CBaseCombatCharacter::vfunc_307 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InViewCone_140CD4840(Entity* entity, const Vector& point)
{
    Vector eye;
    entity->methods->eyePosition(entity, &eye);
    eye.z = point.z;
    float limit = entity->fieldOfView;
    Vector temp;
    const Vector& forward = *entity->methods->forward(entity, &temp);
    Vector delta = { point.x - eye.x, point.y - eye.y, point.z - eye.z };
    float dot = delta.Dot(forward);
    if (limit <= 0)
    {
        if (dot > 0)
            return true;
        return delta.Dot(delta) * limit * limit >= dot * dot;
    }
    if (dot < 0)
        return false;
    return dot * dot >= delta.Dot(delta) * limit * limit;
}
