#include "tier1/utlvector.h"
#include <intrin.h>

namespace
{
struct FastRemoveItem
{
    void* m_pOwner;
    u64   m_q08;
};

struct FastRemoveOwner
{
    u8  m_pad00[0xEF4];
    s32 m_nVecIdx;
};

extern "C" CUtlVector<FastRemoveItem> g_Items_16434D920;

static FORCEINLINE void FastRemove(CUtlVector<FastRemoveItem>& items, s32 index)
{
    if (items.Count() > 0)
    {
        if (index != items.Count() - 1)
            items[index] = items[items.Count() - 1];
        --items.m_Size;
    }
}
}

// @decomp va=0x1405fbaa0 symbol=FastRemoveItem_1405FBAA0 status=cleaned name=FastRemoveItem subsys=client_entities
extern "C" DECOMP_NOINLINE void FastRemoveItem_1405FBAA0(FastRemoveOwner* self)
{
    s32 idx = self->m_nVecIdx;
    if (idx == -1)
        return;
    s32 lastInput = g_Items_16434D920.Count() - 1;
    unsigned lastBits;
    _addcarry_u32(0, static_cast<unsigned>(lastInput), 0, &lastBits);
    s32 last = static_cast<s32>(lastBits);
    if (last == idx)
    {
        FastRemove(g_Items_16434D920, last);
        self->m_nVecIdx = -1;
        return;
    }
    FastRemoveItem moved = g_Items_16434D920[last];
    FastRemove(g_Items_16434D920, last);
    static_cast<FastRemoveOwner*>(moved.m_pOwner)->m_nVecIdx = self->m_nVecIdx;
    g_Items_16434D920[self->m_nVecIdx] = moved;
    self->m_nVecIdx = -1;
}
