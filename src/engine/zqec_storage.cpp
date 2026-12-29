// Engine core: entry, owner, and table teardown helpers.
#include <intrin.h>
#include "tier0/platform.h"

namespace EngineTreeStorage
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


struct Entry
{
    Storage storage;
    int count;
    int reserved;
    byte data[1];
};
struct Table
{
    void *pad;
    Storage storage;
    u64 count;
    void *reserved;
    void *extra;
};
struct Owner
{
    byte pad[0x108];
    Storage storage;
};
extern "C" void ReleaseData_1404800A0(void *);
extern "C" void OpDelete_14117FCF0(void *, size_t);
}
using namespace EngineTreeStorage;

// @decomp va=0x1402b00d0 symbol=DestroyEntry_1402B00D0 status=cleaned name=DestroyEntry subsys=engine_core
extern "C" NOINLINE void DestroyEntry_1402B00D0(Entry *entry)
{
    ReleaseData_1404800A0(entry->data);
    entry->count = 0;
    entry->storage.Purge();
    entry->storage.Purge();
}

// @decomp va=0x14022fc30 symbol=DeleteOwner_14022FC30 status=cleaned name=DeleteOwner subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_14022FC30(Owner *owner)
{
    owner->storage.Purge();
    OpDelete_14117FCF0(owner, 0x160);
    return owner;
}

// @decomp va=0x140269150 symbol=DestroyTable_140269150 status=cleaned name=DestroyTable subsys=engine_core
extern "C" NOINLINE void DestroyTable_140269150(Table *table)
{
    if (void *extra = table->extra)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable[5](g_Allocator_14D40B538, extra);
    }
    table->count = 0;
    table->storage.Purge();
}
