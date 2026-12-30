#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct RenderContext
{
    struct Methods
    {
        void* pad00[87];
        float (*GetAlpha)(RenderContext*);
        void* pad2C0[55];
        void (*GetColor)(RenderContext*, float*);
    }* methods;
};
extern "C" RenderContext* g_Context_141989BE0;
extern "C" __declspec(align(16)) float g_White_141989A90[4];
extern "C" void Update_14040A640(float*);
}

// @decomp va=0x14040a780 symbol=Shader_UpdateModulationColor status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_UpdateModulationColor(const float* tint, u64 flags)
{
    __declspec(align(16)) float color[4];
    RenderContext* context;
    if (flags & (1ULL << 20))
    {
        context = g_Context_141989BE0;
        context->methods->GetColor(context, color);
    }
    else
        _mm_store_ps(color, _mm_load_ps(g_White_141989A90));
    context = g_Context_141989BE0;
    color[3] = context->methods->GetAlpha(context);
    if (flags & (1ULL << 28))
    {
        __m128 value = _mm_loadu_ps(tint);
        _mm_store_ps(color, _mm_mul_ps(value, _mm_load_ps(color)));
    }
    Update_14040A640(color);
}
