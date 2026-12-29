// Engine movie playback: reads a CBik state value.
#include "tier0/platform.h"
#include <windows.h>

namespace
{
struct LockGuard
{
    CRITICAL_SECTION *lock;
    LockGuard(CRITICAL_SECTION *p) : lock(p) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

struct Movie
{
    byte pad[0xe4];
    int value;
    byte pad2[0xa8];
    CRITICAL_SECTION lock;
};

struct MovieEntry
{
    Movie *movie;
    u64 links;
};

struct MovieSystem
{
    void *vtable;
    MovieEntry *entries;
};
}

// @decomp va=0x1402b21b0 symbol=CBik_GetValue_1402B21B0 status=cleaned name=CBik::GetValue subsys=engine_core
extern "C" NOINLINE int CBik_GetValue_1402B21B0(MovieSystem *self, u16 index)
{
    if (index != 0xffff)
    {
        Movie *movie = self->entries[index].movie;
        LockGuard guard(&movie->lock);
        return movie->value;
    }
    return -1;
}
