// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x78];
    volatile short* edictFlags;
};

struct Animating
{
    byte pad[0x58];
    short edictIndex;
    byte pad5a[0xff4 - 0x5a];
    float playbackRate;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void QueueAnimating_140CCCCA0(Animating*);
}

// @decomp va=0x140b4dd70 symbol=Method_140B4DD70 status=cleaned name=CBaseAnimating::SetPlaybackRate subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B4DD70(Animating* self, float playbackRate)
{
    if (self->playbackRate != playbackRate)
    {
        short index = self->edictIndex;
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + index + 32, 0x200);
        self->playbackRate = playbackRate;
    }
    QueueAnimating_140CCCCA0(self);
}
