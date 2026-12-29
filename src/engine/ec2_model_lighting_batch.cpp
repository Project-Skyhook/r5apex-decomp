// Source Engine engine: CModelRender::BuildModelLightingBatch implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ModelRender;
struct LightingState
{
    byte data[80];
};
struct LightingInput
{
    byte reserved[12];
    unsigned index;
    int unused;
    float scale, blend;
};
extern "C" void SetupLighting_140243250(ModelRender*, LightingInput*, unsigned, float, LightingState*, u16*);
extern "C" void BlendLighting_1402434E0(LightingInput*, float, LightingState*, int, int);
}

// @decomp va=0x140243e90 symbol=BuildModelLightingBatch_140243E90 status=cleaned name=CModelRender::BuildModelLightingBatch subsys=engine_core
extern "C" DECOMP_NOINLINE void BuildModelLightingBatch_140243E90(ModelRender* render, int count, byte* input, unsigned stride, LightingState* states, u16* handles)
{
    for (int index = 0; index < count; ++index)
    {
        auto* lighting = reinterpret_cast<LightingInput*>(input + unsigned(index) * stride);
        LightingState* state = states + index;
        state = reinterpret_cast<LightingState*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(state))));
        SetupLighting_140243250(render, lighting, lighting->index, lighting->scale, state, handles + index);
        BlendLighting_1402434E0(lighting, lighting->blend, state, 0, 30);
    }
}
