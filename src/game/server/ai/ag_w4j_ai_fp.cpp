// Source Engine AI: zero-call 3D plane-projected squared distance helper.
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};
} // namespace

// @decomp va=0x140f05710 symbol=PlaneProjectedDistSq_140F05710 status=cleaned name=sub_140f05710 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float PlaneProjectedDistSq_140F05710(const Vec3* a, const Vec3* b, const Vec3* n)
{
    float da = n->x * a->x + n->y * a->y + n->z * a->z;
    float db = b->x * n->x + b->y * n->y + b->z * n->z;
    float dx = (b->x - n->x * db) - (a->x - n->x * da);
    float dy = (b->y - n->y * db) - (a->y - n->y * da);
    float dz = (b->z - n->z * db) - (a->z - n->z * da);
    return dy * dy + dx * dx + dz * dz;
}
