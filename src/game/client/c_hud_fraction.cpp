#include "tier0/platform.h"
#include <intrin.h>

extern "C" float ReadHudValue_1409785F0(u8*);

static FORCEINLINE float ClampUnit(float value)
{
    auto result = _mm_max_ss(_mm_set_ss(value), _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ss(result, _mm_set_ss(1.f)));
}

// @decomp va=0x140978c10 symbol=GetHudFraction_140978C10 status=cleaned name=GetHudFraction subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float GetHudFraction_140978C10(u8* self)
{
    auto* range = reinterpret_cast<float*>(self + 0x2fc);
    float f = (ReadHudValue_1409785F0(self) - range[0]) * range[1];
    float scaled = ClampUnit(f) * range[3] + range[2];
    return ClampUnit(scaled);
}
