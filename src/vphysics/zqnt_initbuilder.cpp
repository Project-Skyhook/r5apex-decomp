#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void* Allocate(size_t size)
{
    Memory();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE void* AllocateZeroed(int size)
{
    void* result = Allocate(size);
    memset(result, 0, size);
    return result;
}

template<class T>
static FORCEINLINE T& Element(T* base, int index)
{
    u64 offset = sizeof(T) * index;
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(base), &address);
    return *reinterpret_cast<T*>(address + offset);
}

struct Source
{
    struct Vertex { float x, y, z; int id; };
    int pointCount;
    Vertex* points;
    byte state[16];
    int edgeCount;
};
struct Solid
{
    struct Point
    {
        float x, y, z;
        int id;
        Solid* owner;
        void* edge;

        FORCEINLINE void Set(float px, float py, float pz)
        {
            x = px;
            y = py;
            z = pz;
        }
    };
    struct Edge
    {
        void* link;
        Solid* owner;
        void* next;
    };
    Source* source;
    byte state[0x50];
    void* head;
    int count;
    Point* points;
    int pointCount;
    Edge* edges;
    int edgeCount;
    byte pad[0x14];
};
struct Hash
{
    void** methods;
    byte state[16];
};
struct Builder
{
    Solid* solid;
    void* result;
    Hash* hash;
};
extern "C" void InitHash_14058A330(Hash*, int);
extern "C" void* g_HashMethods_14139B170[];
extern "C" void Build_1405576A0(Builder*);
}

// @decomp va=0x140556c70 symbol=InitBuilder_140556C70 status=cleaned name=InitBuilder subsys=physics
extern "C" DECOMP_NOINLINE Builder* InitBuilder_140556C70(Builder* self, Source* source)
{
    auto hash = static_cast<Hash*>(Allocate(sizeof(Hash)));
    if (hash)
    {
        InitHash_14058A330(hash, 8);
        hash->methods = g_HashMethods_14139B170;
    }
    else
        hash = nullptr;
    self->hash = hash;

    auto solid = static_cast<Solid*>(Allocate(sizeof(Solid)));
    if (solid)
    {
        solid->head = nullptr;
        solid->count = 0;
        memset(solid, 0, sizeof(Solid));
        solid->source = source;
        solid->pointCount = source->pointCount;
        solid->points = static_cast<Solid::Point*>(AllocateZeroed(solid->pointCount * sizeof(Solid::Point)));
        for (int i = 0; i < solid->pointCount; ++i)
        {
            Source::Vertex& v = source->points[i];
            Solid::Point& p = solid->points[i];
            float y = v.y;
            float z = v.z;
            p.Set(v.x, y, z);
            p.id = v.id;
            Element(solid->points, i).owner = solid;
        }
        solid->edgeCount = source->edgeCount;
        solid->edges = static_cast<Solid::Edge*>(AllocateZeroed(solid->edgeCount * sizeof(Solid::Edge)));
        for (int i = 0; i < solid->edgeCount; ++i)
            Element(solid->edges, i).owner = solid;
        solid->source = nullptr;
    }
    else
        solid = nullptr;
    self->solid = solid;
    solid->source = source;
    self->result = nullptr;
    Build_1405576A0(self);
    return self;
}
