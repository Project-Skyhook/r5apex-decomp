#include "particles/control_point_position.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
using ParticleStorage::ParticleCollection;

static FORCEINLINE int ClampIndex(int index, int count)
{
    int last = count - 1;
    const int result = index < last ? index : last;
    if (result < 0) return 0;
    if (index < last) last = index;
    return last;
}

static FORCEINLINE void CopyVec3(Vector& dst, const Vector& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static FORCEINLINE void MarkDirty(ParticleCollection* self, s32 idx)
{
    if (self->handle != 0xffff)
    {
        const u64 mask = __ll_lshift(1, idx);
        const u64 bit = _mm_cvtsi128_si64(_mm_cvtsi64_si128(mask));
        _ReadBarrier();
        self->changedPoints |= bit;
    }
}

}

// @decomp va=0x1405a8b20 symbol=SetControlPointPosition_1405A8B20 status=cleaned name=SetControlPointPosition subsys=particles
extern "C" DECOMP_NOINLINE void SetControlPointPosition_1405A8B20(
    ParticleCollection* self, s32 idx, const Vector* value)
{
    if (idx < self->count)
    {
        CopyVec3(PointerOps::ThroughSimd(self)->points[ClampIndex(idx, self->count)].position, *value);
        self->highestControlPoint = self->highestControlPoint > idx ? self->highestControlPoint : idx;
    }
    for (ParticleCollection* child = self->firstChild; child; child = child->nextSibling)
        SetControlPointPosition_1405A8B20(child, idx, value);

    MarkDirty(self, idx);
}

// @decomp va=0x1405a8bf0 symbol=SetControlPointOrientation_1405A8BF0 status=cleaned name=SetControlPointOrientation subsys=particles
extern "C" DECOMP_NOINLINE void SetControlPointOrientation_1405A8BF0(
    ParticleCollection* self, s32 idx, const Vector* forward, const Vector* up, const Vector* right)
{
    if (idx < self->count)
    {
        CopyVec3(self->points[ClampIndex(idx, self->count)].forward, *forward);
        CopyVec3(self->points[ClampIndex(idx, self->count)].axis24, *right);
        CopyVec3(self->points[ClampIndex(idx, self->count)].axis30, *up);
        self->highestControlPoint = self->highestControlPoint > idx ? self->highestControlPoint : idx;
    }
    for (ParticleCollection* child = self->firstChild; child; child = child->nextSibling)
    {
        SetControlPointOrientation_1405A8BF0(child, idx, forward, up, right);
    }
    MarkDirty(self, idx);
}
