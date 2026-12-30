// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

struct SphereContact
{
    Vector4D position;
    Vector4D normal;
    float depth;
};

// @decomp va=0x140f703e0 symbol=CollideSpheres_140F703E0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollideSpheres_140F703E0(const Vector* a, float radiusA, const Vector* b, float radiusB, SphereContact* contact)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    float sum = radiusA + radiusB;
    if (distance > sum)
        return 0;
    if (distance <= 0.0f)
    {
        contact->position.x = a->x;
        contact->position.y = a->y;
        contact->position.z = a->z;
        contact->normal.x = 1.0f;
        contact->normal.y = 0.0f;
        contact->normal.z = 0.0f;
        contact->depth = sum;
    }
    else
    {
        float delta = (radiusB - radiusA - distance) * 0.5f;
        float scale = 1.0f / distance;
        contact->normal.x = (a->x - b->x) * scale;
        contact->normal.y = (a->y - b->y) * scale;
        contact->normal.z = (a->z - b->z) * scale;
        contact->position.x = a->x + contact->normal.x * delta;
        contact->position.y = a->y + contact->normal.y * delta;
        contact->position.z = a->z + contact->normal.z * delta;
        contact->depth = sum - distance;
    }
    return 1;
}

struct SphereGeom
{
    byte pad[0x80];
    const Vector* origin;
    byte reserved[0x2e90 - 0x88];
    float radius;
};

// @decomp va=0x140a81bd0 symbol=CollideSpherePair_140A81BD0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollideSpherePair_140A81BD0(SphereGeom* a, SphereGeom* b, int flags, SphereContact* out, int stride)
{
    return CollideSpheres_140F703E0(a->origin, a->radius, b->origin, b->radius, out);
}
