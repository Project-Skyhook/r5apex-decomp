// Source Engine tier0: ConstructAllocator implementation.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <new>

namespace
{
struct Page
{
    void* first;
    void* next;
    volatile LONG index;
    byte reserved[44];
};

struct PageTable
{
    byte header[0x50];

    Page* Pages()
    {
        return reinterpret_cast<Page*>(this + 1);
    }
};

extern "C"
{
    void Error_140464C60(const char*, ...);
    PageTable* FixedPages_14045F0E0();
    PageTable* FallbackPages_14045F1B0();
    void SetupFixed_14045FCB0(void*, int, int, int, int*);
    void SetupFallback_14045F6B0(void*, int, int, int, int*);
    extern void* g_MemoryMethods_14136A7D0[];
    size_t DefaultHandler_1401E3990(size_t);
}

struct PoolLock
{
    CRITICAL_SECTION lock;

    FORCEINLINE PoolLock()
    {
        InitializeCriticalSectionAndSpinCount(&lock, 4000);
    }
};

template<int Count, PageTable* (*GetPages)()>
struct BlockPool
{
    bool initialized;

    struct FreeList
    {
        SLIST_HEADER freeList;
        void* current;
        unsigned size, committed;

        FORCEINLINE FreeList()
        {
            if (reinterpret_cast<size_t>(&freeList) & 15)
            {
                Error_140464C60("CTSListBase: Misaligned list\n");
                __debugbreak();
            }
            InitializeSListHead(&freeList);
            current = nullptr;
        }
    } list;

    void* end;
    PoolLock lock;

    FORCEINLINE BlockPool()
    {
        if (!initialized)
        {
            initialized = true;
            end = nullptr;
            list.size = list.committed = 0;
            PageTable* table = GetPages();
            for (int i = 0; i < Count; ++i)
            {
                Page& page = table->Pages()[i];
                page.first = nullptr;
                InterlockedExchange(&page.index, -1);
                (void)page.index;
                page.next = nullptr;
            }
        }
    }
};

template<int Count, PageTable* (*GetPages)(), void (*Setup)(void*, int, int, int, int*)>
struct SmallBlockHeap
{
    byte lookup[1024];
    BlockPool<Count, GetPages> pools[34];
    PageTable* pages;

    FORCEINLINE SmallBlockHeap()
    {
        pages = GetPages();
        int index = 0;
        Setup(this, 1, 256, 16, &index);
        Setup(this, 257, 512, 32, &index);
        Setup(this, 513, 768, 64, &index);
        Setup(this, 769, 1024, 128, &index);
        Setup(this, 1025, 2048, 256, &index);
    }
};

static_assert(sizeof(BlockPool<512, FallbackPages_14045F1B0>) == 0x60, "Block pool stride");

struct MemoryAllocator
{
    void** methods;
    SmallBlockHeap<15360, FixedPages_14045F0E0, SetupFixed_14045FCB0> fixed;
    SmallBlockHeap<512, FallbackPages_14045F1B0, SetupFallback_14045F6B0> fallback;
    size_t (*handler)(size_t);
    size_t failedSize;
    CRITICAL_SECTION lock;
    bool reporting;
};
}

// @decomp va=0x140461980 symbol=ConstructAllocator status=cleaned name=ConstructAllocator subsys=engine_core
extern "C" DECOMP_NOINLINE MemoryAllocator* ConstructAllocator(MemoryAllocator* allocator)
{
    allocator->methods = g_MemoryMethods_14136A7D0;
    new (&allocator->fixed) decltype(allocator->fixed);
    new (&allocator->fallback) decltype(allocator->fallback);
    allocator->handler = DefaultHandler_1401E3990;
    allocator->failedSize = 0;
    InitializeCriticalSectionAndSpinCount(&allocator->lock, 4000);
    allocator->reporting = false;
    return allocator;
}
