// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier1/utlmemory.h"
#include <intrin.h>

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace
{
struct Node
{
    int next;
    int previous;
    int key;
    int flags;
    byte data[16];
};
struct List
{
    void** methods;
    CUtlMemory<Node> storage;
    int first;
    int count;
    int free;
    int last;
};
struct InvalidNode : Node
{
    InvalidNode()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_set_epi32(1, -1, -1, -1));
    }
};
static FORCEINLINE Node& At(List* list, int index, ptrdiff_t& slot)
{
    static InvalidNode empty;
    slot = index;
    return index != -1 ? list->storage.Base()[slot] : empty;
}
}

// @decomp va=0x14059de80 symbol=PhysicsList_Purge_14059DE80 status=cleaned name=PhysicsList_Purge subsys=physics
extern "C" DECOMP_NOINLINE void PhysicsList_Purge_14059DE80(List* list)
{
    if (list->last != -1)
    {
        // An empty pool starts at the invalid index (-1).
        int index = int(int(list->storage.m_nAllocationCount) != 0) - 1;
        if (int(list->storage.m_nAllocationCount) != 0)
        {
            do
            {
                ptrdiff_t slot;
                if (u32(index) < u32(list->storage.m_nAllocationCount) && index <= list->last &&
                    At(list, index, slot).next != index)
                {
                    list->storage[index].previous = list->free;
                    list->storage.Base()[slot].next = index;
                    list->free = index;
                }
                if (index == list->last)
                    break;
                int next = index + 1;
                index = u32(next) < u32(list->storage.m_nAllocationCount) ? next : -1;
            } while (index != -1);
        }
        list->first = -1;
        list->count = 0;
    }
    list->free = -1;
    list->storage.Purge();
    list->last = -1;
}
