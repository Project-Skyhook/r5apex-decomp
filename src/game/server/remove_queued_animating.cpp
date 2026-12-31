// @decomp-flags /d2SSAOptimizer-
#include "tier1/utlvector.h"
#include <intrin.h>

namespace
{
struct Animating
{
    byte pad[0xb10];
    byte queued, processed;
};
extern "C" CUtlVector<Animating*> g_Queue_1423A2F20;
}

// @decomp va=0x140ccce10 symbol=RemoveQueuedAnimating_140CCCE10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveQueuedAnimating_140CCCE10(Animating* self)
{
    // QueueAnimating sets this flag only after appending the entity.
    if (!self->queued)
        return;
    const int count = g_Queue_1423A2F20.m_Size;
    auto* entries = g_Queue_1423A2F20.Base();
    int index = 0;
    if (count > 0)
    {
        auto* current = entries;
        for (; index < count; ++index, ++current)
        {
            if (*current == self)
                goto remove;
        }
    }
    index = -1;
remove:
    if (count > 0)
    {
        const int last = count - 1;
        int size = count;
        if (index != last)
        {
            entries[index] = entries[last];
            size = g_Queue_1423A2F20.m_Size;
        }
        unsigned result;
        _subborrow_u32(0, static_cast<unsigned>(size), 1, &result);
        g_Queue_1423A2F20.m_Size = static_cast<int>(result);
    }
    self->queued = 0;
    self->processed = 0;
}
