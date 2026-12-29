// CStdMemAlloc destructor implementation
#include "tier0/platform.h"

namespace
{
struct Bucket
{
    byte prefix[0x10];
    byte list[40];
    byte lock[40];
    ~Bucket();
};

struct BucketArray
{
    Bucket elements[34];
};
struct Heap
{
    void* vtable;
    byte reserved[0x408];
    BucketArray small;
    byte lookup[0x410];
    BucketArray large;
    byte padding[32];
    byte lock[40];
    bool compacting;
};
static_assert(offsetof(Heap, lock) == 0x21c0, "Heap lock offset");
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void* InterlockedFlushSList(void*);
extern "C" byte g_BaseTable_14136A688[];
extern "C" void Delete_14117FCF0(void*, size_t);

inline Bucket::~Bucket()
{
    DeleteCriticalSection(lock);
    InterlockedFlushSList(list);
}

}

// @decomp va=0x140461c90 symbol=StdMemAlloc_Destroy_140461C90 status=cleaned name=CStdMemAlloc::vfunc_39 subsys=engine_core
extern "C" DECOMP_NOINLINE Heap* StdMemAlloc_Destroy_140461C90(Heap* heap, unsigned flags)
{
    DeleteCriticalSection(heap->lock);
    heap->large.~BucketArray();
    heap->small.~BucketArray();
    heap->vtable = g_BaseTable_14136A688;
    if (flags & 1)
        Delete_14117FCF0(heap, sizeof(Heap));
    return heap;
}
