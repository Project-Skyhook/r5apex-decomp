// ClipVelocity implementation.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x14084d830 symbol=PM_ClipVelocity status=cleaned name=PM_ClipVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE int PM_ClipVelocity(void* self, const float* in, const float* normal, float* out, float overbounce)
{
    int blocked = 0;
    float angle = normal[2];
    if (angle > 0.0f)
        blocked |= 1;
    if (angle == 0.0f)
        blocked |= 2;

    float backoff = (normal[0] * in[0] + normal[1] * in[1] + normal[2] * in[2]) * overbounce;
    for (int i = 0; i < 3; ++i)
    {
        float change = normal[i] * backoff;
        out[i] = in[i] - change;
        if (out[i] > -0.1 && out[i] < 0.1)
            out[i] = 0.0f;
    }
    return blocked;
}
