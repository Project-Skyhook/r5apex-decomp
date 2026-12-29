// Source Engine particles: BuildCapsule and BuildCylinder implementations.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

struct AxisShape
{
    Vector start;
    float radius;
    Vector displacement;
    float halfLength;
    Vector axis;
    float radiusSquared;
    Vector tangent;
    Vector bitangent;
};

template<int Axis, int Bitangent>
FORCEINLINE void BuildShape(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    const float halfLength = length * 0.5f;
    shape->start.x = origin->x - halfLength * basis[0][Axis];
    shape->start.y = origin->y - halfLength * basis[1][Axis];
    shape->start.z = origin->z - halfLength * basis[2][Axis];
    shape->radius = radius;
    shape->radiusSquared = radius * radius;
    shape->tangent.x = basis[0][0];
    if (Axis == 2)
        shape->bitangent.x = basis[0][Bitangent];
    const float x = basis[0][Axis];
    shape->axis.x = x;
    if (Axis == 1)
        shape->bitangent.x = basis[0][Bitangent];
    shape->tangent.y = basis[1][0];
    if (Axis == 2)
        shape->bitangent.y = basis[1][Bitangent];
    const float y = basis[1][Axis];
    shape->axis.y = y;
    if (Axis == 1)
        shape->bitangent.y = basis[1][Bitangent];
    shape->tangent.z = basis[2][0];
    if (Axis == 2)
        shape->bitangent.z = basis[2][Bitangent];
    const float z = basis[2][Axis];
    shape->axis.z = z;
    if (Axis == 1)
        shape->bitangent.z = basis[2][Bitangent];
    shape->displacement.z = z * length;
    shape->displacement.x = x * length;
    shape->displacement.y = y * length;
    shape->halfLength = halfLength;
}
}

// @decomp va=0x140f58710 symbol=BuildCapsule_140F58710 status=cleaned name=BuildCapsule subsys=particles
extern "C" DECOMP_NOINLINE void BuildCapsule_140F58710(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    BuildShape<2, 1>(shape, origin, basis, length, radius);
}

// @decomp va=0x140f58b30 symbol=BuildCylinder_140F58B30 status=cleaned name=BuildCylinder subsys=particles
extern "C" DECOMP_NOINLINE void BuildCylinder_140F58B30(AxisShape* shape, const Vector* origin, const float (*basis)[4], float length, float radius)
{
    BuildShape<1, 2>(shape, origin, basis, length, radius);
}
