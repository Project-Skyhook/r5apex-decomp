// Source Engine filesystem: ArchiveList_Purge implementation.
#include "tier0/platform.h"

namespace ArchiveStorage {
struct Allocator {
    struct Methods {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct List {
    void** items;
    int count;
};

}
using namespace ArchiveStorage;

// @decomp va=0x140397b10 symbol=ArchiveList_Purge_397B10 status=cleaned name=ArchiveList_Purge subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ArchiveList_Purge_397B10(List* list)
{
    if (list->items)
    {
        for (int i = 0; i < list->count; ++i)
        {
            Allocator* allocator = GetAllocator();
            allocator->ops->free(allocator, list->items[i]);
        }
        Allocator* allocator = g_Allocator_14D40B538;
        list->count = 0;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
        allocator->ops->free(allocator, list->items);
        list->items = nullptr;
    }
}
