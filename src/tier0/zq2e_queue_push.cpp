#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};

struct alignas(16) QueueNode
{
    QueueNode* volatile next;
    int value;
};

extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" bool g_Serialize_14D40BAD4;
extern "C" volatile long g_Pushes_1641E4934;
extern "C" CRITICAL_SECTION g_SerialLock_1641E4938;
extern "C" QueueNode g_End_1641E4960;
extern "C" QueueNode* volatile g_Tail_1641E4970;
extern "C" volatile u64 g_Sequence_1641E4978;
extern "C" volatile long g_Size_1641E4980;
extern "C" SLIST_HEADER g_Free_1641E4990;
extern "C" CRITICAL_SECTION g_LinkLock_1641E49A0;

FORCEINLINE void Advance(QueueNode* tail, u64 seq, QueueNode* next, u64 newSeq)
{
    EnterCriticalSection(&g_LinkLock_1641E49A0);
    if (g_Tail_1641E4970 == tail && g_Sequence_1641E4978 == seq)
    {
        g_Tail_1641E4970 = next;
        g_Sequence_1641E4978 = newSeq;
    }
    LeaveCriticalSection(&g_LinkLock_1641E49A0);
}
}

// @decomp va=0x140466dd0 symbol=QueueOps_Push_140466DD0 status=cleaned name=TSListTests::CQueueOps::Push subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueOps_Push_140466DD0(void*, int value)
{
    if (g_Serialize_14D40BAD4)
        EnterCriticalSection(&g_SerialLock_1641E4938);

    union { QueueNode* node; u64 nodeBits; };
    node = reinterpret_cast<QueueNode*>(InterlockedPopEntrySList(&g_Free_1641E4990));
    if (node)
        node->value = value;
    else
    {
        if (!g_MemAlloc_14D40B538)
            g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
        void* memory = g_MemAlloc_14D40B538->Alloc(sizeof(QueueNode) + 23);
        // Save the original block immediately before the aligned node.
        if (memory)
        {
            node = reinterpret_cast<QueueNode*>((size_t(memory) + 23) & ~size_t(15));
            reinterpret_cast<void**>(node)[-1] = memory;
            node->value = value;
        }
        else
            node = nullptr;
    }
    node->next = &g_End_1641E4960;

    for (;;)
    {
        u64 seq = g_Sequence_1641E4978;
        QueueNode* tail = g_Tail_1641E4970;
        EnterCriticalSection(&g_LinkLock_1641E49A0);
        QueueNode* previous = tail->next;
        if (tail->next == &g_End_1641E4960)
            tail->next = node;
        LeaveCriticalSection(&g_LinkLock_1641E49A0);
        u64 newSeq = seq + 1;
        if (previous == &g_End_1641E4960)
        {
            Advance(tail, seq, node, newSeq);
            break;
        }
        Advance(tail, seq, tail->next, newSeq);
    }

    _InterlockedIncrement(&g_Size_1641E4980);
    if (g_Serialize_14D40BAD4)
        LeaveCriticalSection(&g_SerialLock_1641E4938);
    _InterlockedIncrement(&g_Pushes_1641E4934);
}

