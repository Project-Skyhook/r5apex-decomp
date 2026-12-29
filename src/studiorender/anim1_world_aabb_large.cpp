// Collision property world-space AABB calculation
#include "tier0/platform.h"

namespace
{
struct Vec { float x, y, z; Vec& operator=(const Vec& a) { x = a.x; y = a.y; z = a.z; return *this; } };
struct Entity;
struct Collision
{
    void* methods;
    Entity* owner;
    Vec mins, maxs;
};
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const Vec& (*Origin)(Entity*);
    }* methods;
    byte pad[0x450];
    Collision bounds;
    byte pad2[0x870 - 0x458 - sizeof(Collision)];
    float transform[3][4];
};
extern "C" bool IsRotated_1407F16F0(Collision*);
extern "C" void UpdateTransform_14061F810(Entity*);
extern "C" void TransformBounds_14042F4C0(const float (*)[4], const Vec&, const Vec&, Vec&, Vec&);
}

// @decomp va=0x1407eff80 symbol=WorldSpaceAABB_1407EFF80 status=cleaned name=C_CollisionProperty::vfunc_4 subsys=animation
extern "C" DECOMP_NOINLINE void WorldSpaceAABB_1407EFF80(Collision* c, Vec& mins, Vec& maxs)
{
    const Vec& lo = c->mins;
    const Vec& hi = c->maxs;
    if (IsRotated_1407F16F0(c))
    {
        Entity* owner = c->owner;
        UpdateTransform_14061F810(owner);
        TransformBounds_14042F4C0(owner->transform, lo, hi, mins, maxs);
    }
    else
    {
        const Vec& origin = c->owner->methods->Origin(c->owner);
        mins = {lo.x + origin.x, lo.y + origin.y, lo.z + origin.z};
        maxs = {hi.x + origin.x, hi.y + origin.y, hi.z + origin.z};
    }
}
