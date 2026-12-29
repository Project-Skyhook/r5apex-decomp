// Source Engine networksystem: ResetSnapshotJob implementation.
#include "tier0/platform.h"

namespace
{
struct SnapshotState
{
    int first;
    int second;
};

struct SnapshotEntry
{
    byte reserved[8];
    SnapshotState* state;
};

struct SnapshotJob
{
    int second;
    int first;
    int start;
    int end;
    SnapshotEntry* entry;
    void* context;
};

struct SnapshotDispatcher
{
    struct Methods
    {
        void* reserved[13];
        void (*Dispatch)(SnapshotDispatcher*, SnapshotEntry*, void*, int, int, bool);
    }* methods;
};

extern "C" SnapshotJob g_SnapshotJobs_1670F9EC0[];
extern "C" SnapshotDispatcher* g_SnapshotDispatcher_14B37DE78;
extern "C" void SnapshotEntry_Clear(SnapshotEntry*);
}

// @decomp va=0x14030abd0 symbol=ResetSnapshotJob_14030ABD0 status=cleaned name=ResetSnapshotJob subsys=network
extern "C" DECOMP_NOINLINE void ResetSnapshotJob_14030ABD0(size_t index)
{
    SnapshotJob& job = g_SnapshotJobs_1670F9EC0[index];
    SnapshotEntry_Clear(job.entry);
    job.entry->state->second = job.second;
    job.entry->state->first = job.first;

    auto* dispatcher = g_SnapshotDispatcher_14B37DE78;
    dispatcher->methods->Dispatch(dispatcher, job.entry, job.context, job.start, job.end, true);
}
