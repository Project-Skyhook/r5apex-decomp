#include "tier0/memalloc.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>

namespace
{
struct alignas(16) QueueNode
{
    QueueNode* volatile next;
    void* value;
};

struct Queue
{
    QueueNode end;
    QueueNode* volatile tail;
    volatile u64 sequence;
    volatile long size;
    SLIST_HEADER freeNodes;
    CRITICAL_SECTION lock;

    FORCEINLINE void Advance(QueueNode* old, u64 seq, QueueNode* next, u64 newSeq)
    {
        EnterCriticalSection(&lock);
        if (tail == old && sequence == seq)
        {
            tail = next;
            sequence = newSeq;
        }
        LeaveCriticalSection(&lock);
    }
};
}

// @decomp va=0x140268ee0 symbol=EngineQueue_Push status=cleaned name=EngineQueue_Push subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineQueue_Push(Queue* queue, void* const* value)
{
    auto* node = reinterpret_cast<QueueNode*>(InterlockedPopEntrySList(&queue->freeNodes));
    if (node)
        node->value = *value;
    else
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        void* memory = g_pMemAlloc_14D40B538->AllocImpl(sizeof(QueueNode) + 23);
        if (memory)
        {
            node = reinterpret_cast<QueueNode*>((size_t(memory) + 23) & ~size_t(15));
            reinterpret_cast<void**>(node)[-1] = memory;
            node->value = *value;
        }
        else
            node = nullptr;
    }
    node->next = &queue->end;

    for (;;)
    {
        u64 sequence = queue->sequence;
        queue = reinterpret_cast<Queue*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(queue))));
        QueueNode* tail = queue->tail;
        EnterCriticalSection(&queue->lock);
        QueueNode* previous = tail->next;
        if (tail->next == &queue->end)
            tail->next = node;
        LeaveCriticalSection(&queue->lock);

        u64 nextSequence = sequence + 1;
        if (previous == &queue->end)
        {
            queue->Advance(tail, sequence, node, nextSequence);
            break;
        }
        queue->Advance(tail, sequence, tail->next, nextSequence);
    }
    _InterlockedIncrement(&queue->size);
}
