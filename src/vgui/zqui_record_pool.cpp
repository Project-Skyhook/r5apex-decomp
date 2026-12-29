// Source Engine VGUI: DestroyPool implementation.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
struct Array
{
    T* base;
    s64 capacity, grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
};

struct Entry
{
    void* data[2];
    u16 prev, next;
    u32 flags;
};
struct List
{
    u16 first, last, count;
    u16 prev, next;
};
struct Pool
{
    Array<Entry> entries;
    Array<List> lists;
    u16 first, last, freeList, count, allocated, end;
    byte reserved[12];
    void* data;
    u16 freeEntry, used;
    int size;
};
}

// @decomp va=0x140480d40 symbol=DestroyPool_140480D40 status=cleaned name=DestroyPool subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyPool_140480D40(Pool* pool)
{
    const u16 invalid = 0xffff;
    if (pool->size)
    {
        u16 next = invalid;
        int i = pool->size;
        while (--i >= 0)
        {
            unsigned index = u16(i);
            pool->entries.base[index].next = next;
            pool->entries.base[index].prev = u16(index);
            next = u16(index);
        }
        pool->freeEntry = 0;
        for (u16 i = pool->first; i != invalid; i = pool->lists.base[i].next)
        {
            pool->lists.base[i].first = invalid;
            pool->lists.base[i].last = invalid;
            pool->lists.base[i].count = 0;
        }
        pool->used = 0;
    }
    if (pool->data)
    {
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, pool->data);
    }
    if (pool->end != invalid)
    {
        for (u16 i = pool->first; i != invalid;)
        {
            List& list = pool->lists.base[i];
            u16 next = list.next;
            _ReadWriteBarrier();
            list.prev = i;
            list.next = next == invalid ? pool->freeList : next;
            i = next;
        }
        if (pool->first != invalid)
            pool->freeList = pool->first;
        pool->first = pool->last = invalid;
        pool->count = 0;
    }
    pool->lists.Purge();
    pool->entries.Purge();
}
