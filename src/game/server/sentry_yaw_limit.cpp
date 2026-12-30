#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

extern "C" void UpdateTransform_140D00790(byte*);
extern "C" float Mod_141201D94(float, float);

// @decomp va=0x141039fc0 size=181 symbol=SentryWithinYaw_141039FC0 status=cleaned name=SentryWithinYaw subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SentryWithinYaw_141039FC0(const float* angles, byte* entity, float limit)
{
    angles = reinterpret_cast<const float*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(angles))));

    const float full = 180.f;
    if (limit >= full)
        return true;
    if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        UpdateTransform_140D00790(entity);

    float delta = Mod_141201D94(*reinterpret_cast<float*>(entity + 0x460) - angles[1], 360.f);
    if (delta > full)
        delta -= 360.f;
    else if (delta < -full)
        delta += 360.f;
    return limit >= float(fabs(double(delta)));
}
