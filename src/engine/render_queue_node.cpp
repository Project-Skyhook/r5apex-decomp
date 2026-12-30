#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
extern "C" byte g_RenderNodeVTable_14135DF48[];

struct RenderNode
{
    void* vtbl;
    s32 m_val;
    s32 pad0c;
};

struct RenderQueue
{
    void** vtbl;
    void Add(RenderNode* p, bool b)
    {
        using Fn = void (__fastcall*)(RenderQueue*, RenderNode*, bool);
        reinterpret_cast<Fn>(vtbl[0x80 / 8])(this, p, b);
    }
};

}

// @decomp va=0x1403e2df0 size=105 status=cleaned symbol=QueueRenderNode_1403E2DF0 name=QueueRenderNode subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderNode_1403E2DF0(RenderQueue* self, s32 value)
{
    unsigned bits;
    _addcarry_u32(0, static_cast<unsigned>(value), 0, &bits);
    s32 val = static_cast<s32>(bits);
    RenderNode* node = static_cast<RenderNode*>(MemAlloc_Get()->AllocImpl(sizeof(RenderNode)));
    if (node)
    {
        node->vtbl = g_RenderNodeVTable_14135DF48;
        node->m_val = val;
    }
    else
    {
        node = nullptr;
    }
    self->Add(node, true);
}
