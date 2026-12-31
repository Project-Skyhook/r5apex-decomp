// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StatusOwner
{
    byte reserved[0x2240];
    byte* data;
};
extern "C" u32 g_OffScale_142386238;
extern "C" float GetFovScale_140860F40();
extern "C" float Floor_141201848(float);
}

// @decomp va=0x140861060 symbol=Status_GetClampedDelta_140861060 status=cleaned name=Status_GetClampedDelta subsys=client_entities
extern "C" DECOMP_NOINLINE f32 Status_GetClampedDelta_140861060(StatusOwner* self)
{
    const float scale = GetFovScale_140860F40();
    const float v = scale * *reinterpret_cast<const float*>(self->data + g_OffScale_142386238);
    const __m128 floorValue = _mm_set_ss(Floor_141201848(v + 0.5f));
    const s32 rounded = _mm_cvttss_si32(floorValue);
    const float value = static_cast<float>(rounded);
    _ReadWriteBarrier();
    const float high = value + 35.0f;
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(high), _mm_set_ss(115.0f))) - value;
}
