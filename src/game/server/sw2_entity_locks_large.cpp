// Server allocate entity locks.
#include "tier0/platform.h"

namespace
{
struct Lock
{
    u64 criticalSection[5];
    u32 owner;
    u16 depth;
    bool locked;
};
static_assert(sizeof(Lock) == 48, "Lock layout");

struct Allocator
{
    virtual void Unused() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, unsigned long);

extern "C" Lock** g_Locks_14D4EC350;
extern "C" Lock** g_Locks_14D4EB6E8;
extern "C" Lock** g_Locks_14D4EBF20;
extern "C" Lock** g_Locks_14D4EB6F8;
static const int MaxEntries = 16384;

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(size);
}

static FORCEINLINE Lock* CreateLock()
{
    Lock* lock = static_cast<Lock*>(Allocate(sizeof(Lock)));
    if (lock)
    {
        InitializeCriticalSectionAndSpinCount(lock->criticalSection, 4000);
        lock->depth = 0;
        lock->owner = 0;
        lock->locked = false;
        return lock;
    }
    return nullptr;
}
}

// @decomp va=0x140ce02b0 symbol=AllocateEntityLocks status=cleaned name=AllocateEntityLocks subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllocateEntityLocks()
{
    if (g_Locks_14D4EC350)
        return;
    g_Locks_14D4EC350 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EB6E8 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EBF20 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    g_Locks_14D4EB6F8 = static_cast<Lock**>(Allocate(MaxEntries * sizeof(Lock*)));
    for (int i = 0; i < MaxEntries; ++i)
    {
        g_Locks_14D4EC350[i] = CreateLock();
        g_Locks_14D4EB6E8[i] = CreateLock();
        g_Locks_14D4EBF20[i] = CreateLock();
        g_Locks_14D4EB6F8[i] = CreateLock();
    }
}
