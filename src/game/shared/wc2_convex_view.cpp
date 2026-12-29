#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct ConvexGeometryData
{
    u8 pad_00[0x2e9c];
    Vector origin;
    u8 pad_2ea8[0x10];
    const void* vertices;
    u32 vertexCount;
    const void* polygons;
    u32 polygonCount;
    const void* edges;
    u32 edgeCount;
};

struct ConvexPolyView
{
    u32 vertexCount;
    u32 edgeCount;
    u32 polygonCount;
    Vector origin;
    const void* vertices;
    const void* edges;
    const void* polygons;
    u8 flags[2];
};

}

// @decomp va=0x140a7e170 symbol=ConvexPolyCopyFromGeom_140A7E170 status=matched name=sub_140a7e170 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConvexPolyCopyFromGeom_140A7E170(
    ConvexPolyView* copy, const volatile ConvexGeometryData* geometry)
{
    const void* vertices = geometry->vertices;
    const u32 vertexCount = geometry->vertexCount;
    const void* polygons = geometry->polygons;
    const u32 polygonCount = geometry->polygonCount;
    const void* edges = geometry->edges;
    const u32 edgeCount = geometry->edgeCount;
    const float x = geometry->origin.x;
    const float y = geometry->origin.y;
    const float z = geometry->origin.z;
    if (vertices && vertexCount && polygons && polygonCount && edges && edgeCount)
    {
        volatile ConvexPolyView* output = copy;
        output->vertexCount = vertexCount;
        output->polygonCount = polygonCount;
        output->edgeCount = edgeCount;
        output->polygons = polygons;
        output->edges = edges;
        output->vertices = vertices;
        copy->flags[0] = 0;
        copy->flags[1] = 0;
        output->origin.x = x;
        output->origin.y = y;
        output->origin.z = z;
    }
}
