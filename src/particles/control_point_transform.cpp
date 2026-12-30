#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct ControlPoint
{
    Vector position;
    u8 pad0[0xc];
    Vector forward;
    Vector right;
    Vector up;
    u8 pad1[0x34];
};
static_assert(sizeof(ControlPoint) == 0x70, "ControlPoint");

struct ParticleCollection
{
    u8 pad0[0x14c];
    s32 count;
    ControlPoint* points;
    u8 pad1[0x10];
    ParticleCollection* nextSibling; // 0x168
    u8 pad2[0x30];
    ParticleCollection* firstChild; // 0x1a0
    u8 pad3[0x8];
    u16 groupId; // 0x1b0
    u8 pad4[0x6];
    u64 dirtyMask; // 0x1b8
    u8 pad5[0x28];
    s32 highestControlPoint; // 0x1e8
};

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
    if (self->groupId != 0xffff)
    {
        const u64 mask = 1ull << static_cast<u32>(idx);
        const u64 bit = _mm_cvtsi128_si64(_mm_cvtsi64_si128(mask));
        _ReadBarrier();
        self->dirtyMask |= bit;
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
        CopyVec3(self->points[ClampIndex(idx, self->count)].right, *right);
        CopyVec3(self->points[ClampIndex(idx, self->count)].up, *up);
        self->highestControlPoint = self->highestControlPoint > idx ? self->highestControlPoint : idx;
    }
    for (ParticleCollection* child = self->firstChild; child; child = child->nextSibling)
    {
        SetControlPointOrientation_1405A8BF0(child, idx, forward, up, right);
    }
    MarkDirty(self, idx);
}
