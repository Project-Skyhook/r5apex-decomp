#include "tier0/platform.h"

namespace
{
struct Queue;
using Callback = void (*)(Queue*, u32*);
struct State
{
    byte pad00[0x10];
    u32* data;
};
struct Queue
{
    State* state;
    byte pad08[0x248];
    Callback* callbacks;
    byte pad258[0x30];
    u32 indices[10];
    u32 offsets[10];
    byte pad2D8[0x34];
    u32 count;
};
}

// @decomp va=0x1402db240 symbol=Network_FlushCallbacks status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_FlushCallbacks(Queue* queue)
{
    u32 count = queue->count;
    u32 i = 0;
    do
    {
        queue->callbacks[queue->indices[i]](queue, queue->state->data + queue->offsets[i]);
    } while (++i != count);
    queue->count = 0;
}
