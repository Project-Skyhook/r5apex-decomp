// Source Engine: Inserts a named track handle into the Bink track list under write lock.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

struct TrackList
{
    u16 *data;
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

extern "C" void WaitForWrite_1404630A0(volatile long *);
extern "C" void InsertTrack_140480280(void *, u16 *, const char *);
extern "C" void GrowTracks_1401EA950(TrackList *, s64);

struct WriteGuard
{
    TrackList::WriteLock *lock;
    WriteGuard(TrackList::WriteLock *l) : lock(l)
    {
        if (!(lock->value & 0x10000) && !_InterlockedCompareExchange(&lock->value, 0x10000, 0))
            lock->owner = GetCurrentThreadId();
        else
            WaitForWrite_1404630A0(&lock->value);
    }
    ~WriteGuard()
    {
        memset(lock, 0, sizeof(*lock));
    }
};

// @decomp va=0x1402b2d00 symbol=RegisterMovieTrack_1402B2D00 status=cleaned name=RegisterMovieTrack subsys=engine_core
extern "C" DECOMP_NOINLINE void RegisterMovieTrack_1402B2D00(TrackList *__restrict self, const char *name, u16 track)
{
    auto *lock = &self->writeLock;
    WriteGuard guard(lock);
    u16 slot;
    InsertTrack_140480280(self->storage, &slot, name);
    int index = slot;
    int old = self->count;
    if (old <= index && old < index + 1)
    {
        int size = index + 1;
        int added = size - old;
        if (added)
        {
            s64 grow = size - self->capacity;
            if (grow > 0)
                GrowTracks_1401EA950(self, grow);
            self->count += added;
            _WriteBarrier();
            int tail = self->count - old;
            _WriteBarrier();
            s64 remaining = tail - added;
            if (remaining > 0 && added > 0)
                memmove(self->data + size, self->data + old, remaining * sizeof(u16));
        }
    }
    self->data[index] = track;
}
