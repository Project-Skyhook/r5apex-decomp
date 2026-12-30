// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x28];
    float time;
};

struct AnimationWindow
{
    byte reserved[0x730];
    byte disabled;
    byte gap[0x1f];
    u32 flags;
    byte state[0x1790 - 0x754];
    float start;
    volatile float end;
};

extern "C" Globals* g_pGlobals_14171F448;
}

// @decomp va=0x1407d2430 symbol=Anim_IsWindowOverlap_1407D2430 status=cleaned name=Anim_IsWindowOverlap subsys=animation
extern "C" DECOMP_NOINLINE bool Anim_IsWindowOverlap_1407D2430(const AnimationWindow* self, const AnimationWindow* other)
{
    if (self->flags & 1)
        return true;
    if (other->disabled)
        return false;
    float time = g_pGlobals_14171F448->time;
    float start = other->start;
    if (time < start)
        return false;
    if (other->end >= time && !self->disabled && time >= self->start)
    {
        float end = self->end;
        _ReadBarrier();
        if (end >= time)
            return true;
    }
    if (time >= start && other->end >= time)
    {
        u32 flags = other->flags >> 1;
        _ReadBarrier();
        if (flags & 1)
            return true;
    }
    return false;
}
