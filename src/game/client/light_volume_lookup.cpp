// @decomp-ltcg
#include "tier0/platform.h"
#include <float.h>
#include <cassert>
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct PlaneGroup { float x[4], y[4], z[4], distance[4]; };
struct Volume
{
    u16 count;
    u16 reserved;
    u32 ends[3];
    const PlaneGroup* Groups() const
    {
        return reinterpret_cast<const PlaneGroup*>(this + 1);
    }
};
static_assert(sizeof(Volume) == 16 && sizeof(PlaneGroup) == 64, "Packed volume");
struct LightEnt
{
    byte reserved[0xa80];
    const Volume* volume;
    byte gap[0x38];
    int value;
};
struct VolumeList { LightEnt** entries; byte gap[16]; int count; };
extern "C" VolumeList g_Volumes_16447CA10;
extern "C" int g_nLightDefault_14171FB28;

static DECOMP_NOINLINE bool Light_Contains_1402EBE40(const Volume* volume, const Vector* pt)
{
    // Each volume ends on a marked group. The header holds three 32-bit masks.
    assert(volume->count > 0 && volume->count <= 96);
    const unsigned last = volume->count - 1;
    assert(volume->ends[last >> 5] & (1u << (last & 31)));
    const __m128 x = _mm_set1_ps(pt->x);
    const __m128 y = _mm_set1_ps(pt->y);
    const __m128 z = _mm_set1_ps(pt->z);
    const __m128 initial = _mm_set1_ps(-FLT_MAX);
    __m128 maximum = initial;
    u32 ends = volume->ends[0];
    u32 i = 0;
    const auto* groups = volume->Groups();
    for (;;)
    {
        const auto& group = groups[i++];
        __m128 dot = _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(group.y), y), _mm_mul_ps(_mm_loadu_ps(group.x), x));
        dot = _mm_add_ps(dot, _mm_mul_ps(_mm_loadu_ps(group.z), z));
        maximum = _mm_max_ps(maximum, _mm_add_ps(dot, _mm_loadu_ps(group.distance)));
        if (ends & 1)
        {
            if (_mm_movemask_ps(maximum) == 15)
                return true;
            if (i == volume->count)
                return false;
            maximum = initial;
        }
        ends >>= 1;
        if (!(i & 31))
            ends = volume->ends[i >> 5];
    }
}
}

// @decomp va=0x1406db180 symbol=Light_FindValue_1406DB180 status=cleaned name=Light_FindValue subsys=client_entities
extern "C" DECOMP_NOINLINE int Light_FindValue_1406DB180(const Vector* pt)
{
    const s64 count = g_Volumes_16447CA10.count;
    if (count > 0)
    {
        s64 i = 0;
        do
        {
            LightEnt* ent = g_Volumes_16447CA10.entries[i];
            if (Light_Contains_1402EBE40(ent->volume, pt))
                return ent->value;
        } while (++i < count);
    }
    return g_nLightDefault_14171FB28;
}
