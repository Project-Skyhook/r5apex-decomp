#include <climits>
#include <cassert>
#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"

namespace EnginePriorityQueue
{
struct Queue
{
    CUtlVector<u64> values;
    bool (*less)(const u64&, const u64&);
};
}

using EnginePriorityQueue::Queue;

// @decomp va=0x14026a360 size=396 status=cleaned symbol=PriorityQueueU64_Insert_14026A360 subsys=engine_core
extern "C" DECOMP_NOINLINE void PriorityQueueU64_Insert_14026A360(Queue* queue, const u64& value)
{
    auto& values = queue->values;
    int index = values.Count();
    auto& memory = values.m_Memory;
    assert(index >= 0 && index < INT_MAX);
    const s64 required = index + 1;
    if (required - memory.NumAllocated() > 0 && memory.m_nGrowSize >= 0)
    {
        s64 count = UtlMemory_CalcNewAllocationCount(memory.NumAllocated(), memory.m_nGrowSize, required, sizeof(u64));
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
            memory.m_pMemory = static_cast<u64*>(heap->ReallocImpl(ptr, sizeof(u64) * count));
        }
        else
        {
            IMemAlloc* heap = PointerOps::ThroughSimd(allocator);
            size_t bytes = count * sizeof(u64);
            if (!heap)
                g_pMemAlloc_14D40B538 = heap = CreateGlobalMemAlloc_140462930();
            assert(heap);
            memory.m_pMemory = static_cast<u64*>(heap->AllocImpl(bytes));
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
        u64* base = values.Base();
        auto* slot = base + parent;
        u64 temp = *slot;
        *slot = *PointerOps::ThroughCarry(base + index);
        queue->values[index] = temp;
        index = parent;
    }
}
