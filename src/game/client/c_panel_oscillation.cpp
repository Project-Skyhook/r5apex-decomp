#include <intrin.h>
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Panel
{
    u8 reserved[0x38];
    void* context;
    u8 pad[0xa8 - 0x40];
    u32 flags;
    u8 gap[0xf0 - 0xac];
    float low, range, speed, start;
};
struct Time { u8 pad[16]; float now; };
extern "C" Time* g_Time_14171F448;
extern "C" float Floor_141201848(float);
extern "C" void Register_14097B5C0(void*, Panel*);
}

// @decomp va=0x1409809d0 symbol=SetPanelOscillation_1409809D0 status=cleaned name=SetPanelOscillation subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetPanelOscillation_1409809D0(Panel* self, float low, float high, float speed)
{
    float time = g_Time_14171F448->now;
    if (self->flags & 0x10)
    {
        const double period = 6.283185307179586;
        float phase = float((time - self->start) * self->speed / period);
        phase -= Floor_141201848(phase);
        time -= float(phase * period) / speed;
    }
    self->start = time;
    _ReadWriteBarrier();
    u32 flags = self->flags;
    if (!flags)
    {
        Register_14097B5C0(self->context, self);
        flags = self->flags;
    }
    self->flags = flags | 0x10;
    self->low = low;
    self->range = high - low;
    self->speed = speed;
}
