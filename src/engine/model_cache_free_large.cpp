// Source Engine: Purges and frees a model cache record through the engine allocator.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* methods;
};
struct Record
{
    Record* next;
    u8 reserved[0x58];
    void* storage;
    s64 capacity, grow;
    int count;
    u8 pad[0x14];
    void* volatile handle;
};
}

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void RemoveRecord_1401E5AF0(void*, Record*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" u8 g_poolLock_14172E1A0[];
extern "C" Record* g_freeRecords_14172E190;
extern "C" int g_activeRecords_14172E17C;

static FORCEINLINE void Purge(Record* record)
{
    if (record->grow >= 0)
    {
        if (record->storage)
        {
            void* storage = record->storage;
            Allocator* alloc = g_allocator_14D40B538;
            if (!alloc)
                {
                alloc = CreateAllocator_140462930();
                storage = record->storage;
                g_allocator_14D40B538 = alloc;
            }
            alloc->methods->free(alloc, storage);
            record->storage = nullptr;
        }
        record->capacity = 0;
    }
}

// @decomp va=0x1401e5dc0 symbol=ModelCache_FreeRecord_1401E5DC0 status=cleaned name=ModelCache_FreeRecord subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelCache_FreeRecord_1401E5DC0(void* cache, Record* record)
{
    if (!record->next)
        RemoveRecord_1401E5AF0(cache, record);
    if (record->handle)
        CloseHandle(record->handle);
    record->count = 0;
    Purge(record);
    Purge(record);

    EnterCriticalSection(g_poolLock_14172E1A0);
    --g_activeRecords_14172E17C;
    record->next = g_freeRecords_14172E190;
    g_freeRecords_14172E190 = record;
    LeaveCriticalSection(g_poolLock_14172E1A0);
}
