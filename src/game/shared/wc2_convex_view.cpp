// Source Engine game/shared: ConvexPolyCopyFromGeom, ConvexPolyReleaseVertices, SetGeometryWorkspaceStorage, and ProcessConvexGeometry helpers.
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

// @decomp va=0x140a7e170 symbol=ConvexPolyCopyFromGeom_140A7E170 status=cleaned name=ConvexPolyCopyFromGeom subsys=weapons_and_combat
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

// @decomp va=0x140a7ef50 symbol=ConvexPolyReleaseVertices_140A7EF50 status=cleaned name=ConvexPolyReleaseVertices subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConvexPolyReleaseVertices_140A7EF50(ConvexPolyView* view)
{
    if (const void* vertices = view->vertices)
    {
        if (view->flags[0])
        {
            if (!g_geometryAllocator)
                g_geometryAllocator = CreateGlobalMemAlloc();

            g_geometryAllocator->Free(vertices);
            view->vertices = nullptr;
            return;
        }
    }
    view->vertices = nullptr;
}

namespace
{
struct GeometryWorkspace
{
    u8 pad_00[0x1480];
    const void* storage;
    s32 used;
    s32 capacity;
    u8 pad_1490[0x10];
    bool ownsStorage;
};
}

// @decomp va=0x140a7fe70 symbol=SetGeometryWorkspaceStorage_140A7FE70 status=cleaned name=SetGeometryWorkspaceStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetGeometryWorkspaceStorage_140A7FE70(
    GeometryWorkspace* workspace, const void* storage, void*, s32 capacity)
{
    const void* previous = workspace->storage;
    if (previous != storage && workspace->ownsStorage)
    {
        if (!g_geometryAllocator)
            g_geometryAllocator = CreateGlobalMemAlloc();

        g_geometryAllocator->Free(previous);
        workspace->ownsStorage = false;
    }
    workspace->capacity = capacity;
    workspace->storage = storage;
    workspace->used = 0;
}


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

extern "C" void ProcessConvexViews_140A77FA0(
    GeometryOperation* operation, ConvexPolyView* current, ConvexScratch* input);

// @decomp va=0x140a912a0 symbol=ProcessConvexGeometry_140A912A0 status=cleaned name=ProcessConvexGeometry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProcessConvexGeometry_140A912A0(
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
            ProcessConvexViews_140A77FA0(operation, &operation->current, &input);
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
