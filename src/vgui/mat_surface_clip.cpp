#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry { int reserved[2]; int x, y, x0, x1, y0, y1; };
extern "C" int g_Clip_167F50700[4];
struct Surface
{
    byte pad00[0x18];
    int x;
    int y;
    byte pad20[0x28];
    int extent;
    byte pad4C[0xa4];
    Entry* stack;
    byte padF8[0x10];
    int count;
};
}

// @decomp va=0x140549ac0 symbol=MatSystemSurface_UpdateClip status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void MatSystemSurface_UpdateClip(Surface* self, int x0, int y0, int x1, int y1)
{
    if (!self->count)
        return;
    _ReadBarrier();
    Entry* end = self->stack + self->count;
    auto& top = end[-1];
    top.y1 = y1;
    top.x1 = x1;
    top.x0 = x0;
    top.y0 = y0;
    self->extent = x1 - y1;
    self->x = top.x;
    self->y = top.y;
    g_Clip_167F50700[0] = top.x0;
    g_Clip_167F50700[1] = top.y0;
    g_Clip_167F50700[2] = top.x1;
    g_Clip_167F50700[3] = top.y1;
}
