// Source Engine materialsystem: WaitTextureCopy implementation.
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
    unsigned first, copied, submitted, next;
    unsigned frame, count, completed, updated;
    void* storage;
    CopyJob jobs[8192];
};
extern "C" CopyQueue g_Queue_14C1E13A0;
extern "C" void CopyTextureLevels_1403F00D0(CopyJob*);

static FORCEINLINE void Commit(CopyJob& job)
{
    Texture* texture = job.texture;
    texture->resource->Release();
    texture->resource = job.resource;
    texture->view->Release();
    texture->view = job.newView;
}
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(void*, void*, unsigned, unsigned);
}

// @decomp va=0x1403f04c0 symbol=WaitTextureCopy_1403F04C0 status=cleaned name=WaitTextureCopy subsys=rendering
extern "C" DECOMP_NOINLINE void WaitTextureCopy_1403F04C0(unsigned index)
{
    auto& queue = g_Queue_14C1E13A0;
    AcquireSRWLockExclusive(&queue.lock);
    while (queue.submitted <= index)
        SleepConditionVariableSRW(&queue.ready, &queue.lock, ~0u, 0);
    ReleaseSRWLockExclusive(&queue.lock);

    CopyJob& job = queue.jobs[index & 8191];
    if (job.texture)
    {
        CopyTextureLevels_1403F00D0(&job);
        if (queue.copied == index)
            ++queue.copied;
        Commit(job);
        if (queue.first == index)
            ++queue.first;
        job.texture = nullptr;
        if (job.pending)
        {
            job.pending = nullptr;
            ++queue.completed;
        }
    }
}
