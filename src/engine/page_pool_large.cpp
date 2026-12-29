// Source Engine: Lock-assisted page pool return helpers pushing freed blocks onto SList freelists.

#include "tier0/platform.h"
#include <intrin.h>

namespace PagePools
{
struct Page
{
    byte pad[24];
    volatile long references;
    byte reserved[36];
};

template<int Count>
struct Pool
{
    byte pad[0x30];
    volatile long lock;
    byte reserved[0x14];
    Page pages[Count];
    size_t base;
};
struct FreeList
{
    byte pad[0x10];
    byte head[0x10];
};
extern "C" void LockShared_1404631F0(volatile long*);
extern "C" __declspec(dllimport) void* __stdcall InterlockedPushEntrySList(void*, void*);

static FORCEINLINE bool TryRead(volatile long* lock)
{
    if (*lock & 0x10000)
        return false;
    long readers = u16(*lock);
    return _InterlockedCompareExchange(lock, readers + 1, readers) == readers;
}

template<int Count, int Shift, class Lookup>
static FORCEINLINE void ReturnPage(FreeList* list, void* block, Lookup lookup)
{
    Pool<Count>* pool = lookup();
    size_t base = lookup()->base;
    s64 index = int((reinterpret_cast<size_t>(block) - base) >> Shift);
    if (!TryRead(&pool->lock) && !TryRead(&pool->lock))
        LockShared_1404631F0(&pool->lock);
    _InterlockedDecrement(&pool->pages[index].references);
    InterlockedPushEntrySList(list->head, block);
    _InterlockedDecrement(&pool->lock);
}
}
using namespace PagePools;

extern "C" Pool<15360>* GetPool_14045F0E0();

// @decomp va=0x140460100 symbol=ReturnPage_140460100 status=cleaned name=ReturnPage_140460100 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReturnPage_140460100(FreeList* list, void* block)
{
    ReturnPage<15360, 14>(list, block, GetPool_14045F0E0);
}

extern "C" Pool<512>* GetPool_14045F1B0();

// @decomp va=0x140460670 symbol=ReturnPage_140460670 status=cleaned name=ReturnPage_140460670 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReturnPage_140460670(FreeList* list, void* block)
{
    ReturnPage<512, 16>(list, block, GetPool_14045F1B0);
}
