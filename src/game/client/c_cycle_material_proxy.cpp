// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[118];
        void (*SetInt)(Material*, u16, int);
        void (*SetFloat)(Material*, u16, float);
        void* reserved3C0;
        void (*SetVec2)(Material*, u16, float, float);
        void* reserved3D0;
        void (*SetVec3)(Material*, u16, float, float, float);
        void* reserved3E0;
        void (*SetVec4)(Material*, u16, float, float, float, float);
    }* methods;
};
struct CycleProxy
{
    byte reserved[8];
    Material* volatile material;
    int resultType;
    u16 variable;
    bool easeIn;
    bool easeOut;
    float begin;
    float end;
};
struct CycleState
{
    byte reserved[0xc4];
    float cycle;
};
struct Renderable
{
    struct Methods
    {
        void* reserved[34];
        const CycleState* (*GetCycleState)(Renderable*);
    }* methods;
};
extern "C" double Sin_141202DF0(double);
}

// @decomp va=0x1405da210 symbol=BindCycleMaterial_1405DA210 status=cleaned name=CCycleMaterialProxy::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindCycleMaterial_1405DA210(const CycleProxy* __restrict proxy, Renderable* __restrict renderable)
{
    if (!renderable)
        return;
    const CycleState* state = renderable->methods->GetCycleState(renderable);
    if (!state)
        return;

    float value;
    const float cycle = state->cycle;
    float end = proxy->end;
    float begin = proxy->begin;
    if (begin != end)
    {
        const float fraction = (cycle - begin) / (end - begin);
        __m128 input = _mm_load_ss(&fraction);
        const __m128 zero = _mm_xor_ps(input, input);
        const __m128 clamped = _mm_min_ss(_mm_max_ss(input, zero), _mm_set_ss(1.f));
        value = _mm_cvtss_f32(_mm_add_ss(clamped, _mm_setzero_ps()));
    }
    else
        value = cycle - end >= 0.0f ? 1.0f : 0.0f;

    constexpr double pi = 3.141592653589793;
    if (proxy->easeIn)
    {
        if (proxy->easeOut)
            value = (3.0f - (value + value)) * (value * value);
        else
            value = static_cast<float>(Sin_141202DF0(static_cast<double>(value) * pi * 0.5));
    }
    else if (proxy->easeOut)
        value = static_cast<float>(1.0 - Sin_141202DF0(static_cast<double>(value) * pi * 0.5 + 1.5707963267948966));

    switch (proxy->resultType)
    {
    case 0:
    {
        Material* material = proxy->material;
        material->methods->SetInt(material, proxy->variable, static_cast<int>(value));
        break;
    }
    case 1:
    {
        Material* material = proxy->material;
        material->methods->SetFloat(material, proxy->variable, value);
        break;
    }
    case 2:
    {
        Material* material = proxy->material;
        material->methods->SetVec2(material, proxy->variable, value, value);
        break;
    }
    case 3:
    {
        Material* material = proxy->material;
        material->methods->SetVec3(material, proxy->variable, value, value, value);
        break;
    }
    case 4:
    {
        Material* material = proxy->material;
        material->methods->SetVec4(material, proxy->variable, value, value, value, value);
        break;
    }
    }
}
