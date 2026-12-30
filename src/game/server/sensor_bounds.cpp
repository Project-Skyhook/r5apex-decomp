// @decomp-ltcg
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
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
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
    byte prefix[0x310];
    u32 parent;
    byte reserved[0x5b4 - 0x314];
    u32 flags;
    byte pad[0xb14 - 0x5b8];
    float radius;
    float height;
    float angle;
    byte gap[0xb5c - 0xb20];
    float previousRadius;
    float previousHeight;
};

}

// @decomp va=0x140fbf950 linkage=internal symbol=GetSensorBounds_140FBF950 status=cleaned name=GetSensorBounds subsys=weapons_and_combat
static DECOMP_NOINLINE void GetSensorBounds_140FBF950(Sensor* self, Vector* mins, Vector* maxs)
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

namespace
{
struct ServerGlobals
{
    byte pad[0x10];
    float curtime;
};
}

extern "C" ServerGlobals* gpGlobals_Server_14D4EC368;
extern "C" void SetCollisionBounds_140B73330(void*, Vector*, Vector*);
extern "C" void SetNextThink_140B5CEC0(Sensor*, float, int);

// @decomp va=0x140fbfb40 name=VortexThink symbol=UpdateSensorBounds_140FBFB40 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateSensorBounds_140FBFB40(Sensor* self)
{
    if (self->previousRadius != self->radius || self->previousHeight != self->height)
    {
        self->previousRadius = self->radius;
        self->previousHeight = self->height;

        Vector maxs;
        Vector mins;
        GetSensorBounds_140FBF950(self, &mins, &maxs);
        SetCollisionBounds_140B73330(reinterpret_cast<byte*>(self) + 0x328, &mins, &maxs);
    }
    SetNextThink_140B5CEC0(self, gpGlobals_Server_14D4EC368->curtime, 0);
}
