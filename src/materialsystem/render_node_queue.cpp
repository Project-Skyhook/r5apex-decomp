#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"

namespace
{
struct RenderNode
{
    void* vtbl;
    s32 a;
    s32 b;
    s32 c;
    s32 pad14;
};

struct CommandTarget
{
    void** vtbl;
    void Add(RenderNode* p, bool flag)
    {
        using Fn = void (__fastcall*)(CommandTarget*, RenderNode*, bool);
        reinterpret_cast<Fn>(vtbl[0x80 / 8])(this, p, flag);
    }
};

extern "C" u8 g_NodeVtable_14135DFE0;
}

// @decomp va=0x1403e2680 size=137 status=cleaned symbol=EnqueueRenderNode name=EnqueueRenderNode subsys=materialsystem
extern "C" void EnqueueRenderNode(CommandTarget* input, s32 a, s32 b, s32 c)
{
    CommandTarget* self = PointerOps::ThroughSimd(input);
    RenderNode* n = static_cast<RenderNode*>(MemAlloc_Get()->AllocImpl(sizeof(RenderNode)));
    if (n)
    {
        n->vtbl = &g_NodeVtable_14135DFE0;
        n->a = a;
        unsigned cBits;
        _addcarry_u32(0, static_cast<unsigned>(c), 0, &cBits);
        unsigned bBits;
        _addcarry_u32(0, static_cast<unsigned>(b), 0, &bBits);
        n->b = static_cast<s32>(bBits);
        n->c = static_cast<s32>(cBits);
    }
    else
    {
        n = nullptr;
    }
    self->Add(n, true);
}
