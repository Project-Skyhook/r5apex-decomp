#include "tier0/platform.h"

struct AnimationLayerState
{
    u8 pad00[0x24];
    s32 index;
    u8 pad28[8];
};

struct AnimationLayerOwner
{
    u8 pad00[0x58];
    u32 flags;
    u8 pad5c[0x50c - 0x5c];
    s32 index;
    u8 pad510[0x788 - 0x510];
    AnimationLayerState* layers;
    u8 pad790[16];
    s32 count;
};

// @decomp va=0x1407d7390 symbol=Anim_UpdateLayerFlag status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_UpdateLayerFlag(AnimationLayerOwner* self, bool clear)
{
    constexpr u32 flag = 1u << 22;
    const u32 flags = self->flags;
    const bool bit = ((flags >> 22) & 1) != 0;
    if (bit)
    {
        if (clear)
            self->flags = flags & ~flag;
        return;
    }

    if (clear || self->index >= 0)
        return;

    s32 i = 0;
    const s32 count = self->count;
    if (i < count)
    {
        auto layer = self->layers;
        do
        {
            if (layer->index >= 0)
                return;
            ++i;
            ++layer;
        }
        while (i < count);
    }
    self->flags = flags | flag;
}
