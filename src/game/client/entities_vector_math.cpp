// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity math helper: computes intensity-scaled RGB color vector.
// ---------------------------------------------------------------------------

// @decomp va=0x14061e1d0 symbol=GetIntensityScaledColor_14061E1D0 status=cleaned name=GetIntensityScaledColor subsys=client_entities
extern "C" DECOMP_NOINLINE void GetIntensityScaledColor_14061E1D0(const u8* self, float* out)
{
    const float intensity = (static_cast<float>(self[0x44]) / 255.0f) * 20.0f;
    out[0] = (static_cast<float>(self[0x40]) / 255.0f) * intensity;
    out[1] = (static_cast<float>(self[0x41]) / 255.0f) * intensity;
    out[2] = (static_cast<float>(self[0x42]) / 255.0f) * intensity;
}
