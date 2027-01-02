#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-ltcg
#include "tier1/utlvector.h"

namespace
{
struct Rect
{
    int left, top, right, bottom;
};
struct Stack
{
    byte header[0x80];
    struct Storage { CUtlVector<Rect> items; Rect* base; } storage;
};
struct Context
{
    struct Methods
    {
        void* slots[45];
        void (*SetScissorRects)(Context*, u32, const Rect*);
    }* methods;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void PushRect_1403D4DC0(CUtlVector<Rect>*, const Rect*);
}

// @decomp va=0x1403d48c0 symbol=Render_PushScissorRect_1403D48C0 status=cleaned name=Render_PushScissorRect subsys=rendering
extern "C" DECOMP_NOINLINE void Render_PushScissorRect_1403D48C0(Stack* stack, int left, int top, int right, int bottom)
{
    auto& memory = stack->storage.items.m_Memory;
    s64 count = stack->storage.items.m_Size + 1;
    if (memory.m_nAllocationCount < count)
    {
        if (memory.m_nGrowSize < 0)
            Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, memory.m_nAllocationCount);
        memory.m_nAllocationCount = count;
        if (memory.m_pMemory)
            memory.m_pMemory = static_cast<Rect*>(MemAlloc_Get()->ReallocImpl(memory.m_pMemory, memory.m_nAllocationCount * sizeof(Rect)));
        else
        {
            size_t size = memory.m_nAllocationCount * sizeof(Rect);
            memory.m_pMemory = static_cast<Rect*>(MemAlloc_Get()->AllocImpl(size));
        }
    }
    auto& view = *PointerOps::ThroughCarry(&stack->storage);
    Rect* base = memory.Base();
    view.base = base;
    const int size = stack->storage.items.Count();
    if (size > 0)
    {
        auto& last = base[static_cast<s64>(size) - 1];
        const int previousLeft = last.left;
        left = previousLeft < left ? left : previousLeft;
        const int previousTop = last.top;
        top = previousTop < top ? top : previousTop;
        right = last.right < right ? last.right : right;
        bottom = last.bottom < bottom ? last.bottom : bottom;
    }

    unsigned leftValue;
    _addcarry_u32(0, static_cast<unsigned>(left), 0, &leftValue);
    left = static_cast<int>(leftValue);
    left = left <= right ? left : right;
    top = top <= bottom ? top : bottom;
    Rect area = { left, top, right, bottom };
    PushRect_1403D4DC0(&stack->storage.items, &area);
    area.left = left;
    area.top = top;
    area.right = right;
    area.bottom = bottom;
    g_Context_14D3F7F10->methods->SetScissorRects(g_Context_14D3F7F10, 1, &area);
}
