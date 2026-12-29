// Source Engine networksystem: AllocatePooledRecord implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        byte* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct PooledRecord
{
    byte reserved[0x60];
    void* state;
    byte padding[0x340];
    void* owner;
    byte tail[0x10];
};

extern "C" Allocator* GetAllocator_140462930();
static Allocator* g_Allocator_14D40B538;
extern "C" SLIST_HEADER g_RecordFreeList_16073ADF0;
extern "C" byte g_RecordOwner_1634F1430[];
extern "C" void* ClearPooledRecord_14119FFD0(void*, int, size_t);
__forceinline Allocator* GetRecordAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140317720 symbol=AllocatePooledRecord_140317720 status=cleaned name=AllocatePooledRecord subsys=network
extern "C" DECOMP_NOINLINE PooledRecord* AllocatePooledRecord_140317720()
{
    auto* storage = reinterpret_cast<byte*>(InterlockedPopEntrySList(&g_RecordFreeList_16073ADF0));
    if (!storage)
    {
        auto* allocator = GetRecordAllocator();

        auto* raw = allocator->methods->Allocate(allocator, 999);
        if (raw)
        {
            storage = reinterpret_cast<byte*>((reinterpret_cast<size_t>(raw) + 23) & ~size_t{15});
            reinterpret_cast<byte**>(storage)[-1] = raw;
            auto* record = reinterpret_cast<PooledRecord*>(storage + 16);
            record->state = nullptr;
            ClearPooledRecord_14119FFD0(record, 0, sizeof(PooledRecord));
        }
        else
            storage = nullptr;
    }
    auto* record = reinterpret_cast<PooledRecord*>(storage + 16);
    record->owner = g_RecordOwner_1634F1430;
    return record;
}



