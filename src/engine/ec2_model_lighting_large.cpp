// Source Engine engine: CModelRender::SetModelLightingState implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct PackedLighting
{
    __m128i coefficients[2];
    __m128 extra;
};
struct LightingState
{
    __m128 coefficients[4];
    __m128 extra;
};
struct RenderData
{
    byte reserved0[0x110];
    const PackedLighting* entries;
    byte reserved1[0x60];
    const void* handles;
};
struct Context
{
    struct Methods
    {
        void* addRef;
        void (*Release)(Context*);
        void (*SetLightingHandle)(Context*, const void*, u16);
        void* reserved[25];
        void (*SetLightingState)(Context*, const LightingState*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
extern "C" RenderData* g_RenderData_141740D58;
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" __m128 g_LightingScale_1415BD210;
extern "C" __m128 g_LightingAdjust_1415BD830;
extern "C" unsigned FindLightingIndex_140256720(const void*, int*, u16*);

static FORCEINLINE void UnpackLighting(const PackedLighting* packed, LightingState& state)
{
    const __m128 scale = g_LightingScale_1415BD210;
    __m128i first = _mm_loadu_si128(&packed->coefficients[0]);
    __m128i second = _mm_loadu_si128(&packed->coefficients[1]);
    state.coefficients[0] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(first, first), 16)), scale);
    state.coefficients[1] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(first, first), 16)), scale);
    state.coefficients[2] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(second, second), 16)), scale);
    state.coefficients[3] = _mm_mul_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(second, second), 16)), scale), g_LightingAdjust_1415BD830);
    state.extra = _mm_loadu_ps(reinterpret_cast<const float*>(&packed->extra));
}
}

// @decomp va=0x140243930 symbol=SetModelLightingState_140243930 status=cleaned name=CModelRender::SetModelLightingState subsys=engine_core
extern "C" DECOMP_NOINLINE void SetModelLightingState_140243930(void*, const void* model)
{
    int unusedIndex = -1;
    u16 handle = 0xffff;
    unsigned index = FindLightingIndex_140256720(model, &unusedIndex, &handle);
    LightingState state;
    UnpackLighting(g_RenderData_141740D58->entries + index, state);
    Context* context = g_Materials_14D40B320->methods->GetRenderContext(g_Materials_14D40B320);
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(context))));
    context->methods->SetLightingState(context, &state);
    if (handle != 0xffff)
        context->methods->SetLightingHandle(context, g_RenderData_141740D58->handles, handle);
    context->methods->Release(context);
}

