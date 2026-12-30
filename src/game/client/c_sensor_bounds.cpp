#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>

#include "mathlib/vector.h"
#include "mathlib/fast_sincos.h"

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};

extern "C" EntityEntry g_clientEntities_141F33F58[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_clientEntities_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE void Init(Vector* dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

struct Sensor
{
    byte prefix[0x94];
    u32 flags;
    byte reserved[0x118 - 0x98];
    u32 parent;
    byte pad[0xa04 - 0x11c];
    float radius;
    float height;
    float angle;
};

}

// @decomp va=0x1409fbb00 symbol=GetSensorBounds_1409FBB00 status=cleaned name=GetSensorBounds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetSensorBounds_1409FBB00(Sensor* self, Vector* mins, Vector* maxs)
{
    if (byte(self->flags >> 3) & 1)
    {
        __m128 cs = MathLib::FastSinCos(self->angle * 0.5f * 0.01745329238474369f);
        float cosine = _mm_cvtss_f32(cs);
        float sine = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cs), 0x55)));
        Entity* parent = Resolve(self->parent);
        float radius = self->radius;
        float z = !parent ? 0.f : -self->height;
        static_cast<volatile float&>(mins->y) = -(radius * sine);
        mins->x = radius * cosine;
        static_cast<volatile float&>(mins->z) = z;
        _ReadWriteBarrier();
        Init(maxs, self->radius, self->radius * sine, self->height);
    }
    else
    {
        float r = self->radius * 0.85f;
        Init(mins, r * 0.4f, -r, -r);
        Init(maxs, r, r, r);
    }
}
