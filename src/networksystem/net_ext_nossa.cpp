// Source Engine networksystem: CVEngineServer::vfunc_117 (NotifyEntityTriggerTouches) implementation.
#include "tier0/platform.h"
#include <emmintrin.h>

// @decomp-flags /d2SSAOptimizer-

namespace
{
using Handle = u16;

struct TriggerSystem
{
    struct Methods
    {
        void* reserved[4];
        void (*touch)(TriggerSystem*, Handle, Handle);
    }* methods;
};

struct CollisionSource;

struct CollisionIterator
{
    struct Methods
    {
        void* reserved[2];
        CollisionIterator* (*Next)(CollisionIterator*);
    }* methods;
};

struct Bounds
{
    float minimum[3];
    float reserved;
    float maximum[3];
};

struct CollisionSource
{
    struct Methods
    {
        CollisionIterator* (*GetObjects)(CollisionSource*);
        void* reserved[18];
        unsigned (*GetFlags)(CollisionSource*);
        void* reserved1[4];
        void (*GetBounds)(CollisionSource*, Bounds*);
    }* methods;
};

struct Edict
{
    byte reserved[16];
    CollisionSource* collision;
};

struct CollisionObjects
{
    CollisionSource* source;
    unsigned flags;
    byte reserved[12];
    CollisionIterator* objects[8];
    int count;
    __m128 extent[6];
};

struct TriggerQuery
{
    const byte* methods;
    Handle trigger;
    Handle* hits;
    size_t capacity;
    volatile size_t grow;
    int count;
};

static_assert(offsetof(CollisionObjects, extent) == 0x60, "collision bounds layout");
static_assert(offsetof(TriggerQuery, count) == 0x28, "trigger hit count layout");

struct Allocator
{
    struct Methods
    {
        void* reserved;
        Handle* (*Allocate)(Allocator*, size_t);
    }* methods;
};

extern "C" TriggerSystem* g_Triggers_14B37DE78;
extern "C" byte g_Partition_14C01BB10[];
extern "C" Edict* g_Edicts_16347E400[];
extern "C" const byte g_TriggerQueryVtable_14132B270[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void Enumerate_1402F0FD0(void*, unsigned short, __m128*, int, TriggerQuery*);
extern "C" void DestroyVectorOwner_140259FE0(byte*);
}

// @decomp va=0x140316480 symbol=NotifyEntityTriggerTouches_140316480 status=cleaned name=CVEngineServer::vfunc_117 subsys=network
extern "C" DECOMP_NOINLINE void NotifyEntityTriggerTouches_140316480(void*, short edict)
{
    Bounds bounds;
    TriggerQuery query;
    query.methods = g_TriggerQueryVtable_14132B270;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&query.hits), _mm_set_epi64x(8, 0));
    query.grow = 8;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* hits = allocator->methods->Allocate(allocator, 8 * sizeof(Handle));
    query.trigger = edict;
    query.hits = hits;
    query.count = 0;

    CollisionObjects objects;
    auto* entity = g_Edicts_16347E400[edict];
    auto* source = entity ? entity->collision : nullptr;
    objects.source = source;
    auto* object = source->methods->GetObjects(source);
    objects.count = 0;
    int count;
    do
    {
        object = object->methods->Next(object);
        if (!object)
            break;
        objects.objects[objects.count] = object;
        count = objects.count + 1;
        objects.count = count;
    } while (count < 8);
    source = objects.source;
    objects.flags = source->methods->GetFlags(source);
    source = objects.source;
    source->methods->GetBounds(source, &bounds);

    objects.extent[0] = _mm_set1_ps(bounds.minimum[0]);
    objects.extent[1] = _mm_set1_ps(bounds.minimum[1]);
    objects.extent[2] = _mm_set1_ps(bounds.minimum[2]);
    objects.extent[3] = _mm_set1_ps(bounds.maximum[0]);
    objects.extent[4] = _mm_set1_ps(bounds.maximum[1]);
    objects.extent[5] = _mm_set1_ps(bounds.maximum[2]);
    Enumerate_1402F0FD0(g_Partition_14C01BB10, 1, objects.extent, 0, &query);
    for (int i = 0; i < query.count; ++i)
        g_Triggers_14B37DE78->methods->touch(g_Triggers_14B37DE78, query.hits[i], query.trigger);
    DestroyVectorOwner_140259FE0(reinterpret_cast<byte*>(&query));
}
