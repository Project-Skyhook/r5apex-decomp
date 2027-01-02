#include "tier0/platform.h"

namespace
{
struct Layer
{
    u8 pad[4];
    u32 flags;
    u8 gap[0x10];
    int activity;
    u8 reserved[0x14];
};
struct AnimatingOverlay
{
    byte pad[0x11f0];
    int count;
    byte pad2[4];
    Layer layers[9];
    byte pad3[0x13b5 - (0x11f8 + 9 * sizeof(Layer))];
    byte active[9];
};
}

// @decomp va=0x140ccebd0 size=115 symbol=FindGesture_140CCEBD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindGesture_140CCEBD0(AnimatingOverlay* self, int activity)
{
    int count = self->count;
    int i = 0;
    if (count <= 0)
        return -1;
    s64 index = 0;
    for (; i < count; ++i, ++index)
    {
        if (!self->active[index])
            continue;
        const s64 slot = index != -1 ? index : 0;
        Layer& entry = self->layers[slot];
        if (u8(entry.flags >> 2) & 1)
            continue;
        if (entry.activity != -1 && entry.activity == activity)
            return i;
    }
    return -1;
}
