// Source Engine: Frees a dynamically allocated array of pair entries.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);

FORCEINLINE void FreeData(void* data)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(data);
}

struct PairEntry
{
    byte pad[8];
    void* first;
    void* second;
    byte reserved[8];
};
}

// @decomp va=0x140216050 symbol=DeletePairArray_140216050 status=cleaned name=DeletePairArray subsys=engine_core
extern "C" DECOMP_NOINLINE void* DeletePairArray_140216050(PairEntry* entries)
{
    size_t* header = reinterpret_cast<size_t*>(entries) - 1;
    size_t count = *header;
    PairEntry* end = entries + count;
    while (count)
    {
        --end;
        --count;
        FreeData(end->first);
        FreeData(end->second);
    }
    SizedDelete_14117FCF0(header, *header * sizeof(PairEntry) + sizeof(size_t));
    return header;
}
