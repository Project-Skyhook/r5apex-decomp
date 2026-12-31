// Source Engine engine: builds the per-model studio hardware data, copying vertex
// buffers and unserializing collision models for a cached studio model.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct PhysicsCollision
{
    struct Methods
    {
        void* reserved0[13];
        void (*VCollideLoad)(PhysicsCollision*, void* output, int solidCount, const void* buffer); // +0x68
        void* reserved1[10];
        void (*SetSurfaceProps)(PhysicsCollision*, void* collide, const char* props); // +0xc0
    }* methods;
};

struct EngineMode
{
    byte reserved[0x6c];
    int value;
};

struct VCollideHeader
{
    unsigned short flags : 15;
    unsigned short unused : 1;
};

struct StudioCollide
{
    void** methods;
    int refCount;
    int padding;
    void* collision[4];
};

struct PhysicsSubmesh
{
    byte header[0x10];
    byte* vertices;
    byte reserved0[8];
    byte* indices;
    byte reserved1[8];
    byte* extra;
    byte reserved2[8];
};

struct PhysicsMesh
{
    PhysicsSubmesh* submeshes;
    int submeshCount;
    byte reserved[0x84];
};

struct PhysicsGeometry
{
    PhysicsMesh* meshes;
    int meshCount;
    byte reserved[0xc];
    int size;
};

struct StudioGeometry
{
    void** methods;
    int refCount;
    PhysicsGeometry* geometries;
};

struct StudioHardware
{
    unsigned short flags;
    void* vertexData;
    void* owner;
    StudioCollide* collide;
    StudioGeometry* geometry;
};

struct PhyHeader
{
    int geometryOffset;
    int solidCount;
    int collideInfo;
    byte reserved[4];
    int keyValueOffset;
};

struct StudioHeader
{
    byte reserved0[0xc];
    int surfacePropOffset;
    byte reserved1[0x8c];
    unsigned flags;
    byte reserved2[0x12c];
    int numSolids;
};

struct StudioModelData
{
    StudioHeader* header;
    StudioHardware* hardware;
    byte reserved0[0x10];
    PhyHeader* phy;
    byte* vertexBuffer;
    byte* indexBuffer;
    byte reserved1[0xc];
    unsigned vertexBufferSize;
    unsigned indexBufferSize;
};
}

extern "C" byte g_EngineFlags_14172E0F8;
extern "C" EngineMode* g_StaticPropMode_14172E218;
extern "C" EngineMode* g_SurfacePropMode_14172E2B8;
extern "C" PhysicsCollision* g_PhysicsServices_14D40B338;
extern "C" void* g_CollideMethods_141324AD8[];
extern "C" void* g_PhysicsGeometryMethods_141324D30[];
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" PhysicsGeometry* BuildGeometries_140A8C8B0(void* collide, bool convert);

static FORCEINLINE StudioCollide* NewCollide()
{
    StudioCollide* collide = (StudioCollide*)MemAlloc_Get()->AllocImpl(sizeof(StudioCollide));
    if (collide)
    {
        memset(&collide->refCount, 0, sizeof(StudioCollide) - sizeof(void*));
        collide->methods = g_CollideMethods_141324AD8;
        collide->refCount = 1;
    }
    else
    {
        collide = nullptr;
    }
    return collide;
}

static FORCEINLINE StudioGeometry* NewGeometry()
{
    StudioGeometry* geometry = (StudioGeometry*)MemAlloc_Get()->AllocImpl(sizeof(StudioGeometry));
    if (geometry)
    {
        memset(&geometry->refCount, 0, sizeof(StudioGeometry) - sizeof(void*));
        geometry->methods = g_PhysicsGeometryMethods_141324D30;
        geometry->refCount = 1;
    }
    else
    {
        geometry = nullptr;
    }
    return geometry;
}

// @decomp va=0x1401e3cf0 symbol=LoadStudioHardwareData_1401E3CF0 status=cleaned name=sub_1401e3cf0 subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadStudioHardwareData_1401E3CF0(StudioModelData* model, void*, void* owner, void** vertexData)
{
    StudioHeader* header = model->header;

    StudioHardware* hardware = (StudioHardware*)MemAlloc_Get()->AllocImpl(sizeof(StudioHardware));
    model->hardware = hardware;
    hardware->owner = owner;
    model->hardware->vertexData = *vertexData;
    model->hardware->flags = 0;
    model->hardware->collide = nullptr;
    model->hardware->geometry = nullptr;

    int mode;
    if ((g_EngineFlags_14172E0F8 & 8) || (mode = g_StaticPropMode_14172E218->value) == 2 ||
        (mode == 1 && (header->flags & 0x10)))
    {
        byte* source = model->indexBuffer;
        unsigned size = model->indexBufferSize;
        byte* copy = (byte*)MemAlloc_Get()->AllocImpl(size);
        model->indexBuffer = copy;
        Copy_14119E100(copy, source, model->indexBufferSize);
    }
    else
    {
        model->indexBuffer = nullptr;
    }

    byte* vertices;
    if ((g_EngineFlags_14172E0F8 & 8) && (vertices = model->vertexBuffer) != nullptr)
    {
        unsigned size = model->vertexBufferSize;
        byte* copy = (byte*)MemAlloc_Get()->AllocImpl(size);
        model->vertexBuffer = copy;
        Copy_14119E100(copy, vertices, model->vertexBufferSize);
    }
    else
    {
        model->vertexBuffer = nullptr;
    }

    PhyHeader* phy;
    if (g_PhysicsServices_14D40B338 && (phy = model->phy) != nullptr && header->numSolids)
    {
        model->hardware->collide = NewCollide();
        void* collision = model->hardware->collide->collision;
        PhysicsCollision* physics = g_PhysicsServices_14D40B338;
        if (phy->solidCount >= 1)
        {
            physics->methods->VCollideLoad(physics, collision, 0, (byte*)phy + phy->keyValueOffset);
            ((VCollideHeader*)collision)->flags = (unsigned short)phy->collideInfo;

            model->hardware->geometry = NewGeometry();

            const byte* source = (const byte*)phy + phy->geometryOffset;
            int size = ((const PhysicsGeometry*)source)->size;
            PhysicsGeometry* geometry = (PhysicsGeometry*)MemAlloc_Get()->AllocImpl(size);
            Copy_14119E100(geometry, source, ((const PhysicsGeometry*)source)->size);

            *(byte**)&geometry->meshes += (long long)geometry;
            for (int i = 0; i < geometry->meshCount; ++i)
            {
                PhysicsMesh* mesh = &geometry->meshes[i];
                *(byte**)&mesh->submeshes += (long long)geometry;
                for (int j = 0; j < mesh->submeshCount; ++j)
                {
                    PhysicsSubmesh& submesh = mesh->submeshes[j];
                    submesh.vertices += (long long)geometry;
                    submesh.indices += (long long)geometry;
                    submesh.extra += (long long)geometry;
                }
            }
            model->hardware->geometry->geometries = geometry;
        }
        else
        {
            physics->methods->VCollideLoad(physics, collision, phy->collideInfo, (byte*)phy + phy->geometryOffset);
            model->hardware->geometry = NewGeometry();
            model->hardware->geometry->geometries = BuildGeometries_140A8C8B0(collision, true);
            if (g_SurfacePropMode_14172E2B8->value)
            {
                const char* props = header->surfacePropOffset ? (const char*)header + header->surfacePropOffset : nullptr;
                g_PhysicsServices_14D40B338->methods->SetSurfaceProps(g_PhysicsServices_14D40B338,
                                                                      model->hardware->collide->collision, props);
            }
        }
    }
    model->phy = nullptr;
}
