// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>

namespace
{
struct Renderable
{
    struct Methods
    {
        void* pad[2];
        void (*Update)(Renderable*);
    }* methods;
};

struct Animating
{
    byte pad[0x10];
    Renderable renderable;
    byte pad18[0xF0C - 0x18];
    float scale;
};
}

// @decomp va=0x1405ed750 symbol=Animating_ScaleTransform_1405ED750 status=cleaned name=Animating::ScaleTransform subsys=client_entities
extern "C" DECOMP_NOINLINE void Animating_ScaleTransform_1405ED750(Animating* self, float* matrix)
{
    __m128 scale = _mm_set1_ps(self->scale);
    if (_mm_cvtss_f32(scale) > 1.f + FLT_EPSILON || _mm_cvtss_f32(scale) < 1.f - FLT_EPSILON)
    {
        self->renderable.methods->Update(&self->renderable);
        __m128 a = _mm_mul_ps(_mm_loadu_ps(matrix), scale);
        matrix = reinterpret_cast<float*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(matrix))));
        __m128 b = _mm_mul_ps(_mm_loadu_ps(matrix + 4), scale);
        volatile float* tail = matrix;
        float factor = _mm_cvtss_f32(scale);
        tail[11] = factor * tail[11];
        _mm_storeu_ps(matrix, a);
        _mm_storeu_ps(matrix + 4, b);
        tail[8] = factor * tail[8];
        tail[9] = factor * tail[9];
        _ReadWriteBarrier();
        tail[10] = factor * tail[10];
    }
}
