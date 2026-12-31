#pragma once
#include "tier0/job_types.h"

namespace EngineJobs
{
struct Job
{
    void* context;
    union
    {
        Callback callback;
        void* argument;
    };
    byte queue, flags;
    u16 reserved;
    long count;
    u32 parent, end;
    u64 state;
    void* next;
    u64 counter;
    u32 batchSize;
    u32 reserved3c;
};
static_assert(sizeof(Job) == 64, "Job slot size");

static_assert(offsetof(Job, count) == 0x14, "Job reference count offset");
static_assert(offsetof(Job, state) == 0x20, "Job state offset");
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 JT_AllocateJob();
}
