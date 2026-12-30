#include "tier0/platform.h"

namespace
{
struct RenderState
{
    u32 flags;
    u8 reserved[0xdc];
    int values[3];
};

struct RenderBinding
{
    void* methods;
    RenderState* state;
};
}

// @decomp va=0x140422e80 symbol=UpdateRenderFlags_140422E80 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateRenderFlags_140422E80(void*, RenderBinding* binding)
{
    RenderState* state = binding->state;
    if (state->values[0] || state->values[1] || !state->values[2])
        state->flags |= 2;
    state->flags |= 0x10;
}
