#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct Search
{
    byte data[0x148];
    void* entries;
    size_t capacity;
    ptrdiff_t grow;
    int count;
    intptr_t handle;
    byte state[0x60];
    byte paths[32], visited[32];
    u16 prev, next;
};
struct List
{
    Search* entries;
    u16 capacity;
    byte reserved[18];
    u16 freeHead;
    byte padding[4];
    u16 last;

    bool IsValid(u16 index) const
    {
        if (index < capacity && index <= last)
            return entries[index].prev != index;
        return false;
    }
};
struct FileSystem
{
    struct Methods
    {
        void* slots[125];
        void (*FindClose)(FileSystem*, intptr_t);
    }* methods;
    byte data[0xb8];
    List searches;
};

extern "C" void DestroyElements_14038D200(void*);
extern "C" void Unlink_14038D830(List*, u16);
extern "C" void DestroyFindIterator_14038A090(Search*);
static_assert(sizeof(Search) == 0x218, "Search");
}

// @decomp va=0x14038af00 symbol=FindClose_14038AF00 status=cleaned name=CBaseFileSystem::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FindClose_14038AF00(FileSystem* fs, intptr_t handle)
{
    if (handle < 0)
        return;
    List& list = fs->searches;
    _ReadWriteBarrier();
    u16 index = static_cast<u16>(handle);
    if (!list.IsValid(index))
        return;
    Search& search = list.entries[index];
    if (search.handle != -1)
        fs->methods->FindClose(fs, search.handle);
    search.handle = -1;
    search.count = 0;
    _ReadWriteBarrier();
    if (search.grow >= 0)
    {
        if (search.entries)
        {
            IMemAlloc* allocator = g_pMemAlloc_14D40B538;
            void* entries = search.entries;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                entries = search.entries;
                g_pMemAlloc_14D40B538 = allocator;
            }
            allocator->FreeImpl(entries);
            search.entries = nullptr;
        }
        search.capacity = 0;
    }
    DestroyElements_14038D200(search.paths);
    DestroyElements_14038D200(search.visited);
    Unlink_14038D830(&list, index);
    Search& slot = list.entries[index];
    DestroyFindIterator_14038A090(&slot);
    slot.next = list.freeHead;
    list.freeHead = index;
}
