#include "tier0/platform.h"

namespace {
struct RenderNodeState
{
    u16 tag;
    u8 pad02[10];
    s32 value;
};

struct RenderNode
{
    u8 pad00[0x38];
    RenderNodeState state;
};

struct RenderNodeList
{
    u8 pad00[0x58];
    RenderNode** entries;
    u16 count;
};

}

// @decomp va=0x1403e89d0 symbol=RenderNodes_ResetState status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void RenderNodes_ResetState(RenderNodeList* list)
{
    RenderNode** current = list->entries;
    const u64 count = list->count;
    u64 i = 0;
    const u64 end = reinterpret_cast<u64>(current) + count * sizeof(*current);
    const u64 limit = reinterpret_cast<u64>(current) > end ? 0 : count;
    if (limit == 0)
        return;
    do
    {
        auto* const candidate = &(*current)->state;
        RenderNodeState* state = candidate->tag == 0xffffu ? nullptr : candidate;
        if (state && state->value == -1)
            state->value = -2;
        ++current;
    } while (++i != limit);
}
