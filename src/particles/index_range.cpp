// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct Settings
{
    byte pad[0x7c];
    int id, start, end;
    float lo, hi;
    bool multiply, ignoreOutside, reverse;
};
struct Context
{
    byte pad[0x5c];
    int total;
    byte pad2[0x1c8];
    float* data[25];
    size_t strides[25];

    FORCEINLINE float* Attribute(int id, int i)
    {
        return data[id] + (i / 4) * strides[id] + (i & 3);
    }
};

// @decomp va=0x140ab8fa0 symbol=ParticleIndexRange_140AB8FA0 status=cleaned name=ParticleIndexRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ParticleIndexRange_140AB8FA0(Settings* self, Context* ctx, int first, int countInput, int, int* index)
{
    int count = IndexOps::ThroughSimd(countInput);
    int start, end;
    if (self->reverse)
    {
        start = ctx->total - self->start - 1;
        end = ctx->total - self->end - 1;
        if (self->ignoreOutside && *index > start)
            return;
    }
    else
    {
        if (self->ignoreOutside && *index > self->end)
            return;
        start = self->start;
        end = PointerOps::ThroughCarry(self)->end;
    }
    float span = float(end) - float(start);
    if (span == 0.f)
        span = .1f;
    float delta = self->hi - self->lo;
    while (count--)
    {
        float t = (float(*index) - float(start)) / span;
        if (self->ignoreOutside && (t < 0.f || t > 1.f))
        {
            ++*index;
            ++first;
            continue;
        }
        int id = self->id;
        float* target = ctx->Attribute(id, first);
        __m128 lower = _mm_max_ss(_mm_set_ss(t), _mm_setzero_ps());
        float value = _mm_cvtss_f32(_mm_min_ss(lower, _mm_set_ss(1.f))) * delta + self->lo;
        if (self->multiply)
            value *= *target;
        if ((1u << id) & 0x4800)
            value = float(int(value));
        *target = value;
        ++*index;
        ++first;
    }
}
}
