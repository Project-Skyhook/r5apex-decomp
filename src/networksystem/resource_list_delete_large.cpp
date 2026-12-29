// Source Engine networksystem: ResourceList_Delete implementation.
#include "tier0/platform.h"

namespace ResourceList
{
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct List
{
    void* vtable;
    byte reserved[0x400];
    Storage names;
    byte pad[0x40];
    Storage items;
    int count;
    byte tail[12];
};

extern "C" void* g_ResourceListVTable_141340B80[];
extern "C" void SetResource_1402C6310(List*, void*, bool);
extern "C" void DestroyBase_1404A4CD0(List*);
extern "C" void Delete_14117FCF0(void*, size_t);
}
using namespace ResourceList;

// @decomp va=0x1402c61c0 symbol=ResourceList_Delete_1402C61C0 status=cleaned name=ResourceList_Delete subsys=network
extern "C" DECOMP_NOINLINE List* ResourceList_Delete_1402C61C0(List* list, unsigned flags)
{
    list->vtable = g_ResourceListVTable_141340B80;
    SetResource_1402C6310(list, nullptr, false);
    list->count = 0;
    list->items.Purge();
    list->items.Purge();
    list->names.Purge();
    DestroyBase_1404A4CD0(list);
    if (flags & 1)
        Delete_14117FCF0(list, sizeof(List));
    return list;
}
