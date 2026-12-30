// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utlvector.h"

namespace
{
struct State { byte storage[160]; };
struct Stack { byte header[0x58]; CUtlVector<State> items; State* base; };
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Push_1403D4C30(CUtlVector<State>*, State*);
}

// @decomp va=0x1403d2cc0 symbol=Render_PushState status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_PushState(Stack* stack)
{
    auto& memory = stack->items.m_Memory;
    s64 count = stack->items.m_Size + 1;
    if (memory.m_nAllocationCount < count)
    {
        if (memory.m_nGrowSize < 0)
            Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, memory.m_nAllocationCount);
        memory.m_nAllocationCount = count;
        if (memory.m_pMemory)
            memory.m_pMemory = static_cast<State*>(MemAlloc_Get()->ReallocImpl(memory.m_pMemory, memory.m_nAllocationCount * sizeof(State)));
        else
        {
            size_t size = memory.m_nAllocationCount * sizeof(State);
            memory.m_pMemory = static_cast<State*>(MemAlloc_Get()->AllocImpl(size));
        }
    }
    auto* items = reinterpret_cast<CUtlVector<State>*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(uintptr_t(&stack->items))));
    auto* data = memory.Base();
    stack->base = data;
    _ReadWriteBarrier();
    Push_1403D4C30(items, data + (items->m_Size - 1));
}
