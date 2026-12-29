#include "tier0/platform.h"

namespace
{
struct GeometrySpace;

struct GeometryLink
{
    u8 prefix[0x20];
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

// @decomp va=0x140a81a50 symbol=RemoveGeometry_140A81A50 status=matched name=dxSpace_Client::remove subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RemoveGeometry_140A81A50(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->next)
        geom->next->previousLink = geom->previousLink;
    *geom->previousLink = geom->next;

    --space->count;
    geom->next = nullptr;
    geom->previousLink = nullptr;
    geom->space = nullptr;
    space->cachedGeometry = nullptr;
    InvalidateGeometrySpace_140A816D0(space);
}

// @decomp va=0x140a819a0 symbol=FindGeometry_140A819A0 status=matched name=dxSpace_Client::getGeom subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE GeometryLink* FindGeometry_140A819A0(GeometrySpace* space, s32 index)
{
    GeometryLink* geometry;
    if (space->cachedGeometry && static_cast<u32>(space->cachedIndex) == static_cast<u32>(index) - 1u)
    {
        geometry = space->cachedGeometry->next;
    }
    else
    {
        geometry = space->first;
        for (s32 i = 0; i < index; ++i)
        {
            if (!geometry)
                return nullptr;
            geometry = geometry->next;
        }
    }

    space->cachedIndex = index;
    space->cachedGeometry = geometry;
    return geometry;
}
