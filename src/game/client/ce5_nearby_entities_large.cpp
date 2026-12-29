#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: FindNearbyEntities.
// ---------------------------------------------------------------------------

namespace NearbyEntities
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
};
struct alignas(16) Point
{
    union { __m128 packed; struct { double xy; int z; float w; }; };
    FORCEINLINE Point(Vector v)
    {
        xy = *reinterpret_cast<double*>(&v.x);
        z = *reinterpret_cast<int*>(&v.z);
        w = 1.f;
    }
    FORCEINLINE __m128 Load() const { return packed; }
};
struct Collision
{
    struct Methods
    {
        void* pad;
        const Vector& (*GetMins)(Collision*);
        const Vector& (*GetMaxs)(Collision*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* reserved[2];
        Collision* (*GetCollision)(Entity*);
        void* pad[5];
        const Vector& (*GetOrigin)(Entity*);
    }* methods;
};
struct Enumerator
{
    byte* methods;
    Entity** results;
    int count;
    int capacity;
};
extern "C" byte g_Partition_14C01BAA0[];
extern "C" byte g_Enumerator_14144A430[];
extern "C" bool g_Enumerating_14D4D9655;
extern "C" void EnumBox_1402F0FD0(byte*, u16, __m128*, bool, Enumerator*);

// @decomp va=0x14083b6a0 symbol=FindNearbyEntities_14083B6A0 status=cleaned name=FindNearbyEntities subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNearbyEntities_14083B6A0(Entity* entity, Entity** results, int capacity, float margin, u16 mask)
{
    const Vector& origin = entity->methods->GetOrigin(entity);
    Collision* collision = entity->methods->GetCollision(entity);
    auto getMax = [&]() { Collision* c = entity->methods->GetCollision(entity); return origin + c->methods->GetMaxs(c); };
    Point box[] = { Point(origin + collision->methods->GetMins(collision)),
                    Point(getMax()) };
    __m128 extent = _mm_set_ps(0.f, margin, margin, margin);
    __m128 lo = _mm_sub_ps(box[0].Load(), extent);
    __m128 hi = _mm_add_ps(box[1].Load(), extent);
    Enumerator enumerator;
    enumerator.count = 0;
    enumerator.results = results;
    enumerator.capacity = capacity;
    enumerator.methods = g_Enumerator_14144A430;
    g_Enumerating_14D4D9655 = true;
    __m128 bounds[] =
    {
        _mm_set1_ps(lo.m128_f32[0]), _mm_set1_ps(lo.m128_f32[1]), _mm_set1_ps(lo.m128_f32[2]),
        _mm_set1_ps(hi.m128_f32[0]), _mm_set1_ps(hi.m128_f32[1]), _mm_set1_ps(hi.m128_f32[2])
    };
    EnumBox_1402F0FD0(g_Partition_14C01BAA0, mask, bounds, false, &enumerator);
    g_Enumerating_14D4D9655 = false;
    return enumerator.count;
}
}
