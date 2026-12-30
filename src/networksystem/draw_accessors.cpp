#include "tier0/platform.h"

namespace
{
struct DrawContext
{
    byte pad[0x18];
    byte* program;
    byte pad20[0x28];
    bool dirty, pending;
};
}

extern "C" byte g_DrawSubmitted_14C03F127[];
extern "C" int g_DrawIndex_14C05F3F0;

// @decomp va=0x1402fb430 size=7 symbol=MarkDrawContextDirty status=cleaned
extern "C" DECOMP_NOINLINE void MarkDrawContextDirty(DrawContext* self)
{
    self->dirty = true;
    self->pending = true;
}

// @decomp va=0x1402fb440 size=5 symbol=MarkDrawContextPending status=cleaned
extern "C" DECOMP_NOINLINE void MarkDrawContextPending(DrawContext* self)
{
    self->pending = true;
}

// @decomp va=0x1402fb450 size=11 symbol=GetDrawTransformData status=cleaned
extern "C" DECOMP_NOINLINE byte* GetDrawTransformData(DrawContext* self)
{
    return self->program + 0x3e90;
}

// @decomp va=0x1402fd970 size=17 symbol=OffsetDrawGeneration status=cleaned
extern "C" DECOMP_NOINLINE byte OffsetDrawGeneration(u16 index, byte delta)
{
    return g_DrawSubmitted_14C03F127[index] + delta;
}

// @decomp va=0x1402fd990 size=7 symbol=SetDrawIndex status=cleaned
extern "C" DECOMP_NOINLINE void SetDrawIndex(int index)
{
    g_DrawIndex_14C05F3F0 = index;
}
