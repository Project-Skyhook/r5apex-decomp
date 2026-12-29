// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine materialsystem: TextureCopyWorker implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Resource
{
    virtual void QueryInterface() = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};
struct Texture
{
    byte reserved[0x1e];
    byte slices;
    byte padding[0x141];
    Resource* resource;
    Resource* view;
};
struct CopyJob
{
    void* pending;
    byte reserved[0x20];
    unsigned levels;
    byte pad[0x24];
    Texture* texture;
    void* view;
    unsigned srcLevel, dstLevel, count;
    Resource* resource;
    Resource* newView;
    unsigned frame;
};
static_assert(sizeof(CopyJob) == 0x88, "Texture copy record");
struct CopyQueue
{
    void* reserved;
    void* lock;
    void* state;
    void* ready;
    unsigned first, copied;
    union
    {
        struct { unsigned submitted, next; };
        u64 cursors;
    };
    unsigned frame, count, completed, updated;
    byte reserved2;
    bool stopping;
    CopyJob jobs[8192];
};
extern "C" CopyQueue g_Queue_14C1E13A0;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(void*, void*, unsigned, unsigned);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(void*);
extern "C" __declspec(thread) unsigned g_ThreadIndex_8;
extern "C" volatile __int64 g_ThreadMask_14D40B3D8;
extern "C" void PrepareTextureCopy_1403EFF70(CopyJob*);
}

// @decomp va=0x1403f0230 symbol=TextureCopyWorker_1403F0230 status=cleaned name=TextureCopyWorker subsys=rendering
extern "C" DECOMP_NOINLINE unsigned TextureCopyWorker_1403F0230(void*)
{
    _InterlockedOr64(&g_ThreadMask_14D40B3D8, 1LL << 32);
    g_ThreadIndex_8 = 32;
    auto& queue = g_Queue_14C1E13A0;
    for (;;)
    {
        AcquireSRWLockExclusive(&queue.lock);
        while (queue.submitted == queue.next && !queue.stopping)
            SleepConditionVariableSRW(&queue.state, &queue.lock, ~0u, 0);
        ReleaseSRWLockExclusive(&queue.lock);
        if (queue.stopping)
            return 0;

        PrepareTextureCopy_1403EFF70(&queue.jobs[queue.cursors & 8191]);
        AcquireSRWLockExclusive(&queue.lock);
        ++queue.submitted;
        ReleaseSRWLockExclusive(&queue.lock);
        WakeAllConditionVariable(&queue.ready);
    }
}
