// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Beam_SubdivideNoise.
// ---------------------------------------------------------------------------

namespace
{
struct RandomStream;
extern "C" RandomStream g_BeamRandomStream_141809528;
extern "C" int RandomStream_Generate_14059FFD0(RandomStream*);
}

// @decomp va=0x140769120 symbol=Beam_SubdivideNoise_140769120 status=cleaned name=Beam_SubdivideNoise subsys=client_entities
extern "C" DECOMP_NOINLINE void Beam_SubdivideNoise_140769120(float* samples, int intervals, float scale)
{
    while (intervals >= 2)
    {
        const int midpoint = intervals >> 1;
        const int random = RandomStream_Generate_14059FFD0(&g_BeamRandomStream_141809528);
        const float fraction = float(random) * 4.656612873077393e-10f;
        const float capped = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(0.9999998807907104f)));
        const float displacement = (capped + capped - 1.0f) * scale;
        samples[midpoint] = float((samples[intervals] + samples[0]) * 0.5 + displacement);
        if (midpoint <= 1)
            return;

        scale = float(scale * 0.5);
        Beam_SubdivideNoise_140769120(samples + midpoint, midpoint, scale);
        intervals = midpoint;
    }
}

