// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

// @decomp va=0x140f450a0 symbol=GetCachedDistance status=cleaned name=sub_140f450a0 subsys=particles
extern "C" DECOMP_NOINLINE float GetCachedDistance(const float* cache, const float* start, const float* end, const u8* info)
{
    u8 index = info[12];
    if (index == 255)
    {
        float x = end[0] - start[0];
        float y = end[1] - start[1];
        float z = end[2] - start[2];
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    }
    return cache[index & 31];
}
