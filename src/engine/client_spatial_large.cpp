// Source Engine: CEngineClient::EnumerateOverlaps queries spatial overlaps using entity collision bounds.

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*allocate)(Allocator*, size_t);
    }* methods;
};
struct Box
{
    float mins[4], maxs[4];
};
struct Collision
{
    struct Methods
    {
        void* pad[19];
        int (*flags)(Collision*);
        void* pad2[4];
        void (*bounds)(Collision*, Box*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[2];
        Collision* (*collision)(Entity*);
    }* methods;
};
struct Enumerator
{
    void* methods;
    Entity* entity;
    Collision* collision;
    int flags;
    u8 pad[12];
    Entity** items;
    s64 capacity, grow;
    int count;
};
struct Client
{
    struct Methods
    {
        void* pad[81];
        void (*notify)(Client*, Entity*, Entity*);
    }* methods;
};
}

extern "C" u8 g_enumeratorMethods_14132BEC0[];
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" u8 g_partition_14C01BAA0[];
extern "C" Client* g_client_14B37C3C0;
extern "C" void EnumBox_1402F0FD0(void*, u16, __m128*, bool, Enumerator*);
extern "C" void Cleanup_14025A550(Enumerator*);

// @decomp va=0x1402055f0 symbol=EngineClient_EnumerateOverlaps status=cleaned name=CEngineClient::EnumerateOverlaps subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_EnumerateOverlaps(void*, Entity* entity)
{
    Enumerator enumerator;
    enumerator.methods = g_enumeratorMethods_14132BEC0;
    enumerator.items = nullptr;
    enumerator.capacity = 8;
    enumerator.grow = 8;
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    enumerator.items = static_cast<Entity**>(g_allocator_14D40B538->methods->allocate(g_allocator_14D40B538, 64));
    enumerator.count = 0;
    enumerator.entity = entity;
    enumerator.collision = entity->methods->collision(entity);
    enumerator.flags = enumerator.collision->methods->flags(enumerator.collision);
    Box box;
    enumerator.collision->methods->bounds(enumerator.collision, &box);
    __m128 bounds[6] =
    {
        _mm_set1_ps(box.mins[0]), _mm_set1_ps(box.mins[1]), _mm_set1_ps(box.mins[2]),
        _mm_set1_ps(box.maxs[0]), _mm_set1_ps(box.maxs[1]), _mm_set1_ps(box.maxs[2])
    };
    EnumBox_1402F0FD0(g_partition_14C01BAA0, 1, bounds, false, &enumerator);
    for (int i = 0; i < enumerator.count; ++i)
        g_client_14B37C3C0->methods->notify(g_client_14B37C3C0, enumerator.items[i], enumerator.entity);
    Cleanup_14025A550(&enumerator);
}
