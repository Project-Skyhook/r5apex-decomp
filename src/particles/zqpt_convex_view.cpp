// Particles/physics: processes convex geometry data.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cstring>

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

namespace
{
struct GeometryAllocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(const void*) = 0;
};

static GeometryAllocator* g_geometryAllocator;
}

extern "C" GeometryAllocator* CreateGlobalMemAlloc();

namespace
{
struct ConvexScratch
{
    ConvexPolyView view;
    u8 workspace[0x1400];
};

struct GeometryOperation
{
    u8 pad_00[4];
    s32 kind;
    u8 pad_08[0x18];
    ConvexPolyView current;
};
}

extern "C" void ProcessConvexViews_140F534B0(
    GeometryOperation* operation, ConvexPolyView* current, ConvexScratch* input);

// @decomp va=0x140f68350 symbol=ProcessConvexGeometry_140F68350 status=cleaned name=ProcessConvexGeometry subsys=particles
extern "C" DECOMP_NOINLINE void ProcessConvexGeometry_140F68350(
    GeometryOperation* operation, const volatile ConvexGeometryData* geometry)
{
    const void* vertices = geometry->vertices;
    const u32 vertexCount = geometry->vertexCount;
    const void* polygons = geometry->polygons;
    const u32 polygonCount = geometry->polygonCount;
    const void* edges = geometry->edges;
    const u32 edgeCount = geometry->edgeCount;
    const f32 x = geometry->origin.x;
    const f32 y = geometry->origin.y;
    const f32 z = geometry->origin.z;

    if (vertices && vertexCount && polygons && polygonCount && edges && edgeCount)
    {
        ConvexScratch input;
        std::memset(&input, 0, sizeof(input));

        input.view.origin.x = x;
        input.view.origin.y = y;
        input.view.origin.z = z;
        input.view.vertexCount = vertexCount;
        input.view.polygonCount = polygonCount;
        input.view.edgeCount = edgeCount;
        input.view.polygons = polygons;
        input.view.edges = edges;
        input.view.vertices = vertices;
        input.view.flags[0] = 0;
        input.view.flags[1] = 0;

        u8 ownsVertices = 0;
        if (operation->kind == 23)
        {
            ProcessConvexViews_140F534B0(operation, &operation->current, &input);
            ownsVertices = input.view.flags[0];
            vertices = input.view.vertices;
        }
        if (vertices && ownsVertices)
        {
            if (!g_geometryAllocator)
                g_geometryAllocator = CreateGlobalMemAlloc();

            g_geometryAllocator->Free(vertices);
        }
    }
}
