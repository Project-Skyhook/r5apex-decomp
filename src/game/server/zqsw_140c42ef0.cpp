// Server: computes distance relative to a reference radius.
#include "tier0/platform.h"
#include <intrin.h>
extern "C" u8* g_Reference_14D4ECEF8;
extern "C" u8* g_Globals_14D4EC368;
extern "C" float GetRadius_140C42E60(float);

// @decomp va=0x140c42ef0 symbol=DistanceFromRadius_140C42EF0 status=cleaned name=DistanceFromRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE float DistanceFromRadius_140C42EF0(const float* pos)
{
    u8* p = g_Reference_14D4ECEF8;
    float dx = pos[0] - *(float*)(p + 0xb40);
    float dy = pos[1] - *(float*)(p + 0xb44);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_140C42E60(*(float*)(g_Globals_14D4EC368 + 0x28)) - d;
}
