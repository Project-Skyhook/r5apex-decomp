#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
extern "C" volatile long g_Started_16721507C;
extern "C" bool g_Timer_1696CC5B9;
extern "C" IMemAlloc* g_Instance_16A27E000;
extern "C" byte g_Buffer_167F4D240[];
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" IMemAlloc* InitAllocator_140461980(void*);

static FORCEINLINE IMemAlloc* CreateAllocator()
{
    if (_InterlockedCompareExchange(&g_Started_16721507C, 1, 0) != 0)
    {
        while (!g_Instance_16A27E000)
        {
            if (!g_Timer_1696CC5B9)
            {
                g_Timer_1696CC5B9 = true;
                timeBeginPeriod(1);
            }
            Sleep(0);
        }
    }
    else
        g_Instance_16A27E000 = InitAllocator_140461980(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

static FORCEINLINE void Free(void* allocation)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    g_pMemAlloc_14D40B538->FreeImpl(allocation);
}

struct alignas(16) Entry
{
    byte prefix[32];
    void* first;
    void* second;

    FORCEINLINE ~Entry()
    {
        if (first)
        {
            Free(first);
            first = nullptr;
        }
        void* allocation = second;
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateAllocator();
        g_pMemAlloc_14D40B538->FreeImpl(allocation);
        second = nullptr;
    }
};

extern "C" void Delete_14117FCF0(void*, size_t);

struct Batch
{
    int firstCount;
    byte reserved0[4];
    void* first;
    int secondCount;
    byte reserved1[4];
    void* second;
    int count;
    byte reserved2[4];
    Entry* entries;
};
}

// @decomp va=0x1405579a0 symbol=ReleaseBatch_1405579A0 status=cleaned name=ReleaseBatch subsys=physics
extern "C" DECOMP_NOINLINE void ReleaseBatch_1405579A0(Batch* batch)
{
    Free(batch->second);
    IMemAlloc* allocator = g_pMemAlloc_14D40B538;
    void* first = batch->first;
    batch->second = nullptr;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    allocator->FreeImpl(first);
    batch->first = nullptr;

    if (Entry* entries = batch->entries)
    {
        // The aligned array header stores the element count before the first entry.
        byte* base = reinterpret_cast<byte*>(entries) - alignof(Entry);
        size_t count;
        memcpy(&count, base, sizeof(count));
        Entry* end = entries + count;
        for (size_t i = count; i--;)
            (--end)->~Entry();
        memcpy(&count, base, sizeof(count));
        Delete_14117FCF0(base, count * sizeof(Entry) + alignof(Entry));
    }
    PointerOps::ThroughSimd(batch)->entries = nullptr;
    batch = PointerOps::ThroughCarry(batch);
}
