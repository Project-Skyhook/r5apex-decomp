// Source Engine networksystem: RecordSpatialTraceHit implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct HitRecord
{
    byte kind;
    byte flags;
    u16 reserved;
    float fraction;
    float normal[3];
    u32 material;
    const void* surface;
};

struct TraceResult
{
    byte reserved[0x50];
    float direction[4];
    byte pad[0x40];
    HitRecord hit;
};

struct Trace
{
    byte reserved[0x24];
    u32 flags;
    byte pad[0x2b0];
    TraceResult* result;
};

template<int Lane>
FORCEINLINE __m128 Broadcast(__m128 x)
{
    return _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(x), Lane * 0x55));
}
}

// @decomp va=0x1402def90 symbol=RecordSpatialTraceHit_1402DEF90 status=cleaned name=RecordSpatialTraceHit subsys=network
extern "C" DECOMP_NOINLINE void RecordSpatialTraceHit_1402DEF90(
    Trace* trace, const void* surface, const float* fraction, const float* normal)
{
    if (trace->flags & 0x10)
    {
        const __m128 product = _mm_mul_ps(_mm_loadu_ps(trace->result->direction), _mm_load_ps(normal));
        const __m128 x = Broadcast<0>(product);
        const __m128 y = Broadcast<1>(product);
        const __m128 z = Broadcast<2>(product);
        const __m128 dot = _mm_add_ps(_mm_add_ps(y, x), z);
        if (_mm_movemask_ps(_mm_cmple_ps(_mm_setzero_ps(), dot)))
            return;
    }

    HitRecord& hit = trace->result->hit;
    hit.kind = 1;
    hit.flags = 0x86;
    const __m128i normalBits = _mm_loadu_si128(reinterpret_cast<const __m128i*>(normal));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(hit.normal), normalBits);
    const __m128 z = _mm_castsi128_ps(_mm_shuffle_epi32(
        _mm_load_si128(reinterpret_cast<const __m128i*>(normal)), 0xfa));
    _ReadWriteBarrier();
    const __m128 frac = _mm_loadu_ps(fraction);
    hit.normal[2] = _mm_cvtss_f32(z);
    hit.fraction = _mm_cvtss_f32(frac);
    hit.material = 0;
    hit.surface = surface;
}


