// Source Engine engine: RecyclePendingEntries implementation.
#include "tier0/platform.h"

namespace
{
struct PendingEntry
{
    u64 reserved;
    void* first;
    void* second;
    void* third;
    byte padding[16];
};

struct PendingEntries
{
    byte reserved[0x10];
    PendingEntry entries[32];
    int count;
};

extern "C" byte g_FreeEntryList_14D4F3D20[];
extern "C" byte g_FreeSecondaryList_14D4F3D10[];
extern "C" __declspec(dllimport) void* InterlockedPushEntrySList(void*, void*);
}

// @decomp va=0x1401d9ef0 symbol=RecyclePendingEntries_1401D9EF0 status=cleaned name=RecyclePendingEntries subsys=engine_core
extern "C" DECOMP_NOINLINE void RecyclePendingEntries_1401D9EF0(PendingEntries* queue)
{
    for (int i = 0; i < queue->count; ++i)
    {
        const auto& entry = queue->entries[i];
        InterlockedPushEntrySList(g_FreeEntryList_14D4F3D20, entry.first);
        InterlockedPushEntrySList(g_FreeSecondaryList_14D4F3D10, entry.second);
        InterlockedPushEntrySList(g_FreeEntryList_14D4F3D20, entry.third);
    }
    queue->count = 0;
}


