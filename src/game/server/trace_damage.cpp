// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <limits>

namespace
{
struct Vector
{
    float x, y, z;

    __forceinline __m128 Load() const
    {
        return _mm_movelh_ps(_mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(this))), _mm_load_ss(&z));
    }
};
struct Hit { byte data[56]; };
struct Trace { byte data[0x130]; };
struct Entity
{
    struct Methods
    {
        void* slots[62];
        void (*Touch)(Entity*, void*, Trace*, Hit*);
    }* methods;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;
    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& slot = g_Entities_14241F1A8[value & 65535];
        return slot.serial == value >> 16 ? slot.entity : nullptr;
    }
};
struct alignas(16) Query
{
    void* methods;
    Vector start, end;
    unsigned mask, count;
    Handle handles[16];
    Hit hits[16];
    byte pad[8];
    Trace trace;
    unsigned ignoreMask;
    byte scratch[0x1f40 - 0x524];
};
static_assert(offsetof(Query, handles) == 0x28, "handle array");
static_assert(offsetof(Query, hits) == 0x68, "hit array");
static_assert(offsetof(Query, trace) == 0x3f0, "trace");
static_assert(offsetof(Query, ignoreMask) == 0x520, "mask");
static_assert(sizeof(Query) == 0x1f40, "query");

struct Ray
{
    __m128 x, y, z;
    __m128 invX, invY, invZ;
};
extern "C" void* g_QueryMethods_14159A500[];
extern "C" byte g_Partition_14C01BB10[];
extern "C" void Enumerate_1402F15A0(void*, int, Ray*, const Vector*, Query*);
extern "C" void ApplyMultiDamage_140C37D50();
}

static DECOMP_NOINLINE void TraceAttackToTriggers_140E87E00(void*, void* damage, const Vector& start, const Vector& end)
{
    Query query{};
    query.methods = g_QueryMethods_14159A500;
    query.start = start;
    query.end = end;
    query.mask = 0x46404033;
    query.count = 0;
    for (auto& handle : query.handles)
        handle.value = ~0u;
    query.ignoreMask = ~0x46404033u;

    Ray ray;
    __m128 p0 = start.Load();
    __m128 p1 = end.Load();
    __m128 sx = _mm_load_ss(&start.x);
    __m128 sy = _mm_load_ss(&start.y);
    ray.z = _mm_set1_ps(start.z);
    ray.y = _mm_shuffle_ps(sy, sy, 0);
    __m128 delta = _mm_sub_ps(p1, p0);
    // A parallel axis has an infinite inverse direction for the slab test.
    const __m128 parallel = _mm_cmpeq_ps(delta, _mm_setzero_ps());
    const __m128 one = _mm_set1_ps(1.f);
    const __m128 infinity = _mm_set1_ps(std::numeric_limits<float>::infinity());
    const __m128 divisor = _mm_or_ps(_mm_and_ps(parallel, one), _mm_andnot_ps(parallel, delta));
    const __m128i inverse = _mm_castps_si128(_mm_or_ps(_mm_and_ps(parallel, infinity),
        _mm_andnot_ps(parallel, _mm_div_ps(one, divisor))));
    ray.x = _mm_shuffle_ps(sx, sx, 0);
    ray.invX = _mm_castsi128_ps(_mm_shuffle_epi32(inverse, 0));
    ray.invY = _mm_castsi128_ps(_mm_shuffle_epi32(inverse, 0x55));
    ray.invZ = _mm_castsi128_ps(_mm_shuffle_epi32(inverse, 0xaa));
    Enumerate_1402F15A0(g_Partition_14C01BB10, 2, &ray, &end, &query);
    for (unsigned i = 0; i < query.count && i < 16; ++i)
    {
        Entity* ent = query.handles[i].Get();
        if (!ent)
            continue;
        ent->methods->Touch(ent, damage, &query.trace, &query.hits[i]);
        ApplyMultiDamage_140C37D50();
    }
}

namespace
{
struct alignas(16) DamageInfo { byte storage[0x80]; };
extern "C" void* g_pWorld_14D4ECEF8;
extern "C" void DmgCtor_140C37840(DamageInfo*);
extern "C" void DmgFill_140D067E0(void*, int, void*, void*, void*, DamageInfo*);
}
// @decomp va=0x140e87fd0 symbol=TraceDamage_140E87FD0 status=cleaned name=ScriptTraceAttackToTriggers subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceDamage_140E87FD0(void* entity, int amount, void* attacker, void* inflictor, void* extra, const Vector& start, const Vector& end, const Vector* /*direction*/)
{
    DamageInfo damage;
    DmgCtor_140C37840(&damage);
    if (!attacker)
        attacker = g_pWorld_14D4ECEF8;
    DmgFill_140D067E0(entity, amount, attacker, inflictor, extra, &damage);
    TraceAttackToTriggers_140E87E00(entity, &damage, start, end);
}
