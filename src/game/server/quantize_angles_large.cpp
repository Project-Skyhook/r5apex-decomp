// Server angle quantization helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float Floor_141201848(float);

namespace
{
static FORCEINLINE float Quantize(float angle)
{
    float turns = angle / 360.0f;
    float wrapped = (turns - Floor_141201848(turns)) * 360.0f;
    constexpr float scale = 8192.0f / 360.0f;
    u32 encoded = u32(_mm_cvtss_si64(_mm_set_ss((wrapped - 0.0f) * scale)));
    return float(encoded) / scale + 0.0f;
}
}

// @decomp va=0x140d04470 symbol=QuantizeAngles_140D04470 status=cleaned name=QuantizeAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE void QuantizeAngles_140D04470(float* angles)
{
    angles[0] = Quantize(angles[0]);
    angles[1] = Quantize(angles[1]);
    angles[2] = Quantize(angles[2]);
}
