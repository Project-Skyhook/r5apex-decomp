// Source Engine: Purges all tracked entries from the Bink track list under write lock.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

struct TrackList
{
    void *data;
    s64 capacity, grow;
    int count;
    byte pad2[4];
    byte storage[0x60];
    struct WriteLock
    {
        volatile long value;
        unsigned owner;
    } writeLock;
};

struct MovieAllocator
{
    struct VTable
    {
        void *pad[5];
        void (*Free)(MovieAllocator *, void *);
    } *vtable;
};

extern MovieAllocator *g_Allocator_14D40B538;
extern "C" MovieAllocator *GetAllocator_140462930();
extern "C" void WaitForWrite_1404630A0(volatile long *);
extern "C" void ClearStorage_140480600(void *);


// @decomp va=0x1402b2c60 symbol=PurgeTracks_1402B2C60 status=cleaned name=PurgeTracks subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTracks_1402B2C60(TrackList *self)
{
    auto *lock = &self->writeLock;
    if (!(lock->value & 0x10000) && !_InterlockedCompareExchange(&lock->value, 0x10000, 0))
        lock->owner = GetCurrentThreadId();
    else
        WaitForWrite_1404630A0(&lock->value);

    self->count = 0;
    if (self->grow >= 0)
    {
        if (self->data)
        {
            auto *allocator = g_Allocator_14D40B538;
            auto *storage = self->data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                storage = self->data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable->Free(allocator, storage);
            self->data = nullptr;
        }
        self->capacity = 0;
    }

    ClearStorage_140480600(self->storage);
    *reinterpret_cast<volatile u64 *>(&lock->value) = 0;
}
