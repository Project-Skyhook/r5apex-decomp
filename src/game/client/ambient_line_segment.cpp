// @decomp-flags /fp:strict
// @decomp-ltcg
#include "mathlib/vector.h"
#include <cstring>
#include <intrin.h>
#include "tier0/pointer_bits.h"

namespace
{
struct Ray
{
    Vector origin;
    Vector delta;
};
struct Entity
{
    struct Methods
    {
        void* reserved[8];
        const Vector& (*Origin)(Entity*);
    }* methods;
    byte pad[0xa24 - 8];
    bool hasRay;
    byte reserved[11];
    byte list[0x18];
    int count;
};

extern "C" void Transform_1405A97B0(Entity*, const Vector&, Vector&);
extern "C" void Append_1406988D0(void*, const Ray&);
extern "C" void SetAbsOrigin_14061E9A0(Entity*, const Vector&);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE bool Finite(float value)
{
    u32 bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return (bits & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool VectorIsValid_1401F9060(const Vector& v)
{
    return Finite(v.x) && Finite(v.y) && Finite(v.z);
}
}

// @decomp va=0x1405e2e00 symbol=SetAmbientLineSegment_1405E2E00 status=cleaned name=SetAmbientLineSegment subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmbientLineSegment_1405E2E00(Entity* self, const Vector& start, const Vector& end)
{
    if (VectorIsValid_1401F9060(start) && VectorIsValid_1401F9060(end))
    {
        self->hasRay = true;
        SetAbsOrigin_14061E9A0(self, start);
        self->count = 0;
        _ReadWriteBarrier();
        Ray ray;
        Vector local;
        Entity* receiver = PointerOps::ThroughCarry(self);
        _ReadBarrier();
        const auto* methods = self->methods;
        const Vector& origin = methods->Origin(receiver);
        Transform_1405A97B0(self, origin, ray.origin);
        Transform_1405A97B0(self, end, local);
        float x = local.x - ray.origin.x;
        float y = local.y - ray.origin.y;
        float z = local.z - ray.origin.z;
        ray.delta.x = x;
        ray.delta.y = y;
        ray.delta.z = z;
        Append_1406988D0(self->list, ray);
        return;
    }
    return Warning_1408DDB70("Invalid line segment endpoints specified for AmbientGeneric. At least one component was infinite.");
}
