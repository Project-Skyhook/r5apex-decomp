// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TextProperty
{
    const char* name;
    byte pad08[0x18];
    const char* label;
    byte pad28[0x10];
    void (**methods)();
    byte pad40[0x10];
    void* first;
    void* second;
};
}

// @decomp va=0x1402b43a0 size=32 symbol=SampleNormalizedValue status=cleaned
extern "C" DECOMP_NOINLINE float SampleNormalizedValue(const float* sample)
{
    float value = sample[1] / 6.5f;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_setzero_ps()), _mm_set_ss(1.f)));
}

// @decomp va=0x1402179d0 size=30 symbol=ResetTextProperty status=cleaned
extern "C" DECOMP_NOINLINE void ResetTextProperty(TextProperty* self)
{
    self->label = "";
    self->name = "";
    using Reset = void (*)(TextProperty*, void*, void*);
    reinterpret_cast<Reset>(self->methods[9])(self, self->first, self->second);
}

// @decomp va=0x1402b4380 size=31 symbol=SampleNormalizedBase status=cleaned
extern "C" DECOMP_NOINLINE float SampleNormalizedBase(const float* sample)
{
    float value = sample[0] / 26.0f;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_setzero_ps()), _mm_set_ss(1.f)));
}
