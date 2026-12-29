// Tier0 log record release helper
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Record
{
    byte prefix[0x48];
    void* data;
    byte tail[0x168];
};
struct Lock
{
    byte storage[64];
};
extern "C" Record g_Records_14D40BB20[];
extern "C" Lock g_Locks_1641E4480[];
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" void ClearRecord_140468940(Record*, int);
extern "C" void* Fill_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140469140 symbol=ReleaseRecord_140469140 status=cleaned name=ReleaseRecord subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseRecord_140469140(Record** slot)
{
    Record* record = *slot;
    Lock* lock = &g_Locks_1641E4480[record - g_Records_14D40BB20];
    AcquireSRWLockExclusive(lock);
    ClearRecord_140468940(record, 2);
    void* data = record->data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            data = record->data;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->Free(data);
    }
    Fill_14119FFD0(record, 0, sizeof(Record));
    *slot = nullptr;
    ReleaseSRWLockExclusive(lock);
}
