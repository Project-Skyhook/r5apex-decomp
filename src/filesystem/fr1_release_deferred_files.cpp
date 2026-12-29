// Source Engine filesystem: ReleaseDeferredFileHandles implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct DeferredFile
{
    byte next[0x10];
    void* handle;
    bool closeHandle;
};

extern "C" byte g_DeferredFiles_1635A3C80[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) DeferredFile* InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) DeferredFile* InterlockedFlushSList(void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
}

// @decomp va=0x14038f080 symbol=ReleaseDeferredFileHandles_14038F080 status=cleaned name=ReleaseDeferredFileHandles subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseDeferredFileHandles_14038F080()
{
    for (DeferredFile* entry = InterlockedPopEntrySList(g_DeferredFiles_1635A3C80);
         entry;
         entry = InterlockedPopEntrySList(g_DeferredFiles_1635A3C80))
    {
        if (entry)
        {
            if (entry->handle && entry->closeHandle)
                CloseHandle(entry->handle);
            Allocator* allocator = g_Allocator_14D40B538;
            void* allocation = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(entry) & ~uintptr_t(7))[-1];
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
        }
    }
    InterlockedFlushSList(g_DeferredFiles_1635A3C80);
}
