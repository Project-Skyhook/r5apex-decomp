// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// @decomp-ltcg
#include "mathlib/vector.h"
#include "tier0/wide_bits.h"

namespace
{
struct Aabb
{
    Vector mins;
    Vector maxs;
};

struct MeshTriangle
{
    Vector4D points[3];
    u8 reserved30[0x50];
};

struct TriangleMotion
{
    u8 reserved00[0x68];
    Vector velocity0;
    Vector velocity1;
    Vector velocity2;
    u8 reserved8C[0xc];
};

struct Mesh
{
    u8 reserved00[0x30];
    const MeshTriangle* triangles;
    const TriangleMotion* motion;
};
static_assert(sizeof(MeshTriangle) == 0x80, "Mesh triangle size");
static_assert(sizeof(TriangleMotion) == 0x98, "Triangle motion size");

static DECOMP_NOINLINE void AddPointToBounds_140F6EA80(Aabb* box, const Vector4D* p)
{
    if (box->mins.x > p->x) box->mins.x = p->x;
    if (p->x > box->maxs.x) box->maxs.x = p->x;
    if (box->mins.y > p->y) box->mins.y = p->y;
    if (p->y > box->maxs.y) box->maxs.y = p->y;
    if (box->mins.z > p->z) box->mins.z = p->z;
    if (p->z > box->maxs.z) box->maxs.z = p->z;
}

static FORCEINLINE void Extend(Aabb* box, float x, float y, float z)
{
    if (box->mins.x > x) box->mins.x = x;
    if (x > box->maxs.x) box->maxs.x = x;
    if (box->mins.y > y) box->mins.y = y;
    if (y > box->maxs.y) box->maxs.y = y;
    if (box->mins.z > z) box->mins.z = z;
    if (z > box->maxs.z) box->maxs.z = z;
}
}

// @decomp va=0x140f59620 symbol=ComputeSweptTriangleBounds_140F59620 status=cleaned name=ComputeSweptTriangleBounds subsys=physics
extern "C" void ComputeSweptTriangleBounds_140F59620(const Mesh* self, Aabb* box, int index, float interval)
{
    if (!self->triangles || !self->motion)
        return;

    box->mins.z = 1.0e37f;
    box->mins.y = 1.0e37f;
    box->mins.x = 1.0e37f;
    box->maxs.z = -1.0e37f;
    box->maxs.y = -1.0e37f;
    box->maxs.x = -1.0e37f;
    AddPointToBounds_140F6EA80(box, &self->triangles[index].points[0]);
    AddPointToBounds_140F6EA80(box, &self->triangles[index].points[1]);
    AddPointToBounds_140F6EA80(box, &self->triangles[index].points[2]);

    // Include each vertex at both ends of the sweep.
    const TriangleMotion* motions = self->motion;
    const ptrdiff_t offset = WideOps::ThroughCarry<ptrdiff_t>(static_cast<ptrdiff_t>(index) * static_cast<ptrdiff_t>(sizeof(TriangleMotion)));
    const TriangleMotion& velocity = *reinterpret_cast<const TriangleMotion*>(reinterpret_cast<const u8*>(motions) + offset);
    const MeshTriangle& triangle = self->triangles[index];
    const float x0 = interval * velocity.velocity0.x + triangle.points[0].x;
    const float y0 = interval * velocity.velocity0.y + triangle.points[0].y;
    const float z0 = interval * velocity.velocity0.z + triangle.points[0].z;
    const float x1 = interval * velocity.velocity1.x + triangle.points[1].x;
    const float y1 = interval * velocity.velocity1.y + triangle.points[1].y;
    const float z1 = interval * velocity.velocity1.z + triangle.points[1].z;
    const float x2 = interval * velocity.velocity2.x + triangle.points[2].x;
    const float y2 = interval * velocity.velocity2.y + triangle.points[2].y;
    const float z2 = interval * velocity.velocity2.z + triangle.points[2].z;

    Extend(box, x0, y0, z0);
    Extend(box, x1, y1, z1);
    Extend(box, x2, y2, z2);

    // Pad the swept bounds for contact tests.
    box->mins.x -= 0.05f;
    box->mins.y -= 0.05f;
    box->mins.z -= 0.05f;
    box->maxs.x += 0.05f;
    box->maxs.y += 0.05f;
    box->maxs.z += 0.05f;
}
