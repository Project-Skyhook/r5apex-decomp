// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ViewEffects_GetLongestShake.
// ---------------------------------------------------------------------------

namespace
{
struct Shake
{
    byte reserved0[8];
    float duration;
    byte reserved1[0x30];
};

struct ViewEffects
{
    byte reserved0[0x30];
    Shake activeShakes[16];
    intptr_t shakeCount;
};
}

// @decomp va=0x140770350 symbol=ViewEffects_GetLongestShake_140770350 status=cleaned name=ViewEffects_GetLongestShake subsys=client_entities
extern "C" DECOMP_NOINLINE Shake* ViewEffects_GetLongestShake_140770350(ViewEffects* effects)
{
    const intptr_t count = effects->shakeCount;
    if (!count)
        return nullptr;
    Shake* longest = effects->activeShakes;
    for (int i = 0; i < count; ++i)
    {
        Shake* current = &effects->activeShakes[i];
        if (current->duration > longest->duration)
            longest = current;
    }
    return longest;
}

