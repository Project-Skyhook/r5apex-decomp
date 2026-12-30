#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    byte pad[0x870];
    float matrix[3][4];
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
struct Locations
{
    byte pad[0x3dc];
    unsigned parent;
    byte reserved[0x26fc - 0x3e0];
    Vector traversalMid;
    byte gap[0x10];
    Vector traversalForwardDirection;
    Vector traversalReferencePosition;
};

extern "C" Entry g_Entities_141F33F58[];
extern "C" void UpdateTransform_14061F810(Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    unsigned serial = handle >> 16;
    return g_Entities_141F33F58[u16(handle)].serial == serial ? g_Entities_141F33F58[u16(handle)].entity : nullptr;
}

static FORCEINLINE float Transform(const Vector& point, const float* row)
{
    float x = point.x * row[0];
    float y = row[1] * point.y;
    float z = row[2] * point.z;
    return y + x + z;
}

static FORCEINLINE Vector* WorldDirection(unsigned handle, Vector* output, const Vector& point)
{
    // Traversal callers resolve the movement parent before requesting this direction.
    Entity* parent = Resolve(handle);
    UpdateTransform_14061F810(parent);
    output->x = Transform(point, parent->matrix[0]);
    output->y = Transform(point, parent->matrix[1]);
    const float* rowz = parent->matrix[2];
    output->z = Transform(point, rowz);
    return output;
}

static FORCEINLINE Vector* WorldPoint(unsigned handle, Vector* output, const Vector& point)
{
    // Like the direction getter, the connected traversal requires a resolved parent.
    Entity* parent = Resolve(handle);
    UpdateTransform_14061F810(parent);
    output->x = Transform(point, parent->matrix[0]) + parent->matrix[0][3];
    output->y = Transform(point, parent->matrix[1]) + parent->matrix[1][3];
    const float* rowz = parent->matrix[2];
    output->z = Transform(point, rowz) + rowz[3];
    return output;
}
}

// @decomp va=0x140867390 symbol=GetTraversalReferencePosition_140867390 status=cleaned name=GetTraversalReferencePosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetTraversalReferencePosition_140867390(Locations* self, Vector* output)
{
    self = reinterpret_cast<Locations*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
    return WorldPoint(self->parent, output, self->traversalReferencePosition);
}

// @decomp va=0x1408674c0 symbol=GetTraversalMidpoint_1408674C0 status=cleaned name=GetTraversalMidpoint subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetTraversalMidpoint_1408674C0(Locations* self, Vector* output)
{
    self = reinterpret_cast<Locations*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
    return WorldPoint(self->parent, output, self->traversalMid);
}
// @decomp va=0x1408675f0 symbol=GetTraversalForwardDirection_1408675F0 status=cleaned name=GetTraversalForwardDirection subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetTraversalForwardDirection_1408675F0(Locations* self, Vector* output)
{
    self = reinterpret_cast<Locations*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(self))));

    return WorldDirection(self->parent, output, self->traversalForwardDirection);
}
