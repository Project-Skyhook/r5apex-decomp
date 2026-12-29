#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <stdlib.h>

namespace
{
struct Node { Node* next; };
struct Page { byte pad[40], head[16], other[8]; };
template<int Count>
struct Pool
{
    byte pad[0x48];
    Page pages[Count];
    byte* base;
};
struct Bucket
{
    byte pad[16];
    u64 header, chain;
    byte* volatile current;
    byte* end;
    unsigned blockSize, count;
};
extern "C" __declspec(dllimport) Node* __stdcall InterlockedFlushSList(void*);
extern "C" __declspec(dllimport) Node* __stdcall InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) Node* __stdcall InterlockedPushEntrySList(void*, Node*);
extern "C" __declspec(dllimport) u16 __stdcall QueryDepthSList(void*);
extern "C" Pool<15360>* GetPool_14045F0E0();
extern "C" Pool<512>* GetPool_14045F1B0();
extern "C" int Compare_140461120(const void*, const void*);
extern "C" int Compare_140461180(const void*, const void*);

template<int Size, class Lookup, class Compare>
static FORCEINLINE bool RemovePages(Bucket* bucket, byte** pages, int count, bool sort, Lookup lookup, Compare compare)
{
    byte** ends = (byte**)_alloca((sizeof(byte*) * count + 15) & ~size_t(15));
    size_t unused = 0;
    for (int i = 0; i < count; ++i)
    {
        ends[i] = pages[i] + Size;
        if (bucket->current >= pages[i] && bucket->current < ends[i])
        {
            unused = (ends[i] - bucket->current) / bucket->blockSize;
            _InterlockedExchangePointer((void* volatile*)&bucket->current, nullptr);
        }
    }
    void* headList = &bucket->header;
    int expected = (Size / bucket->blockSize) * count - int(unused);
    int removed = 0;
    if (sort && bucket->count - count != 1)
    {
        auto* pool = lookup();
        byte* base = pool->base;
        Node* node = InterlockedFlushSList(headList);
        int total = 0;
        int* order = (int*)_alloca((sizeof(int) * bucket->count + 15) & ~size_t(15));
        while (node)
        {
            Node* next = node->next;
            int i;
            for (i = 0; i < count; ++i)
            {
                if ((byte*)node >= pages[i] && (byte*)node < ends[i])
                {
                    ++removed;
                    goto advance;
                }
            }
            {
                ptrdiff_t page = int(((byte*)node - base) / Size);
                void* list = pool->pages[page].head;
                if (!QueryDepthSList(list))
                    order[total++] = int(page);
                InterlockedPushEntrySList(list, node);
            }
        advance:
            node = next;
        }
        if (total > 1)
            qsort(order, total, sizeof(int), compare);
        for (int i = 0; i < total; ++i)
        {
            while (Node* n = InterlockedPopEntrySList(pool->pages[order[i]].head))
                InterlockedPushEntrySList(headList, n);
        }
    }
    else
    {
        Node* head = (Node*)(bucket->chain & ~15ull);
        Node** link = &head;
        while (*link && removed != expected)
        {
            Node* node = *link;
            int i;
            for (i = 0; i < count; ++i)
            {
                if ((byte*)node >= pages[i] && (byte*)node < ends[i])
                {
                    *link = node->next;
                    ++removed;
                    break;
                }
            }
            if (i == count)
                link = &node->next;
        }
        if ((u64)head & 15)
            __debugbreak();
        bucket->chain = (bucket->chain & 15) | ((u64)head & ~15ull);
        if ((bucket->chain & ~15ull) != (u64)head)
            __debugbreak();
    }
    return expected == removed;
}
}

// @decomp va=0x140460a40 symbol=RemovePages_140460A40 status=cleaned name=sub_140460a40 subsys=engine_core
extern "C" bool RemovePages_140460A40(Bucket* bucket, byte** pages, int count, bool sort)
{
    return RemovePages<16384>(bucket, pages, count, sort, GetPool_14045F0E0, Compare_140461120);
}

// @decomp va=0x140460db0 symbol=RemovePages_140460DB0 status=cleaned name=sub_140460db0 subsys=engine_core
extern "C" bool RemovePages_140460DB0(Bucket* bucket, byte** pages, int count, bool sort)
{
    return RemovePages<65536>(bucket, pages, count, sort, GetPool_14045F1B0, Compare_140461180);
}
