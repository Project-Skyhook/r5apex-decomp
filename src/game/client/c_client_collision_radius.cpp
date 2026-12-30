// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    byte reserved[0x14c];
    Vector origin;
    byte gap[0x458 - 0x158];
    byte collision[1];
};
extern "C" float DistanceSquared_1407F04A0(byte*, const Vector*);
extern "C" void UpdateOrigin_14061F810(Entity*);
}

// @decomp va=0x14085bc30 symbol=IsWithinRadius_14085BC30 status=cleaned name=IsWithinRadius subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsWithinRadius_14085BC30(Entity* self, Entity* other, float radius, const Vector* point)
{
    if (radius < 0.0f)
        return false;
    const float limit = radius * radius;
    if (DistanceSquared_1407F04A0(other->collision, point) > limit)
    {
        UpdateOrigin_14061F810(self);
        if (DistanceSquared_1407F04A0(other->collision, &self->origin) > limit)
            return false;
    }
    return true;
}
