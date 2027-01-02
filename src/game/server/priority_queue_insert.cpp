#include <climits>
#include <cassert>
#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"

namespace ServerPriorityQueue
{
struct Element { u64 bits; };
static_assert(sizeof(Element) == 8, "Queue element size");
struct Queue
{
    CUtlVector<Element> values;
    bool (*less)(const Element&, const Element&);
};
}

using ServerPriorityQueue::Element;
using ServerPriorityQueue::Queue;
// @decomp va=0x140d10300 size=396 symbol=PriorityQueueInsert_140D10300 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PriorityQueueInsert_140D10300(Queue* queue, const Element& value)
{
    auto& values = queue->values;
    int index = values.Count();
    auto& memory = values.m_Memory;
    assert(index >= 0 && index < INT_MAX);
    const s64 required = index + 1;
    if (required - memory.NumAllocated() > 0 && memory.m_nGrowSize >= 0)
    {
        s64 count = UtlMemory_CalcNewAllocationCount(memory.NumAllocated(), memory.m_nGrowSize, required, sizeof(Element));
        if (count < required)
        {
            if (!count && required < 0)
                count = -1;
            else
                while (count < required)
                    count = (count + required) / 2;
        }
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        memory.m_nAllocationCount = count;
        _ReadBarrier();
        auto* ptr = memory.Base();
        if (ptr)
        {
            IMemAlloc* heap = allocator;
            if (!heap)
            {
                heap = CreateGlobalMemAlloc_140462930();
                count = memory.NumAllocated();
                ptr = memory.Base();
                g_pMemAlloc_14D40B538 = heap;
            }
            assert(heap);
            memory.m_pMemory = static_cast<Element*>(heap->ReallocImpl(ptr, sizeof(Element) * count));
        }
        else
        {
            IMemAlloc* heap = PointerOps::ThroughSimd(allocator);
            size_t bytes = count * sizeof(Element);
            if (!heap)
                g_pMemAlloc_14D40B538 = heap = CreateGlobalMemAlloc_140462930();
            assert(heap);
            memory.m_pMemory = static_cast<Element*>(heap->AllocImpl(bytes));
        }
    }
    assert(memory.Base() && required <= memory.NumAllocated());
    ++values.m_Size;
    values[index] = value;
    while (index)
    {
        int parent = (index + 1) / 2 - 1;
        auto less = queue->less;
        if (less(values[index], values[parent]))
            break;
        Element* base = values.Base();
        auto* slot = base + parent;
        Element temp = *slot;
        *slot = *PointerOps::ThroughCarry(base + index);
        queue->values[index] = temp;
        index = parent;
    }
}
