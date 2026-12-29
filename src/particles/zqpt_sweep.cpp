#include "tier0/platform.h"

namespace
{
struct GeometrySpace;

struct GeometryLink
{
    u8 prefix[0x14];
    s32 sweepIndex;
    u8 pad_18[8];
    GeometryLink* next;
    GeometryLink** previousLink;
    GeometrySpace* space;
};

struct GeometrySpace
{
    u8 prefix[0x2e90];
    s32 count;
    GeometryLink* first;
    u8 pad_2ea0[4];
    s32 cachedIndex;
    GeometryLink* cachedGeometry;
};
}

extern "C" void InvalidateGeometrySpace_140A816D0(GeometrySpace* space);

static FORCEINLINE void UnlinkGeometry(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->next)
        geom->next->previousLink = geom->previousLink;
    *geom->previousLink = geom->next;

    --space->count;
    geom->next = nullptr;
    geom->previousLink = nullptr;
    geom->space = nullptr;
    space->cachedGeometry = nullptr;
}

extern "C" void SweepSpace_RemoveIdx_140F6AF20(u8* space, s32* index);

// @decomp va=0x140f6c4f0 symbol=RemoveSweepGeometry_140F6C4F0 status=cleaned name=sub_140f6c4f0 subsys=particles
extern "C" DECOMP_NOINLINE void RemoveSweepGeometry_140F6C4F0(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->sweepIndex != -1)
        SweepSpace_RemoveIdx_140F6AF20(reinterpret_cast<u8*>(space), &geom->sweepIndex);

    UnlinkGeometry(space, geom);
    InvalidateGeometrySpace_140A816D0(space);
}
