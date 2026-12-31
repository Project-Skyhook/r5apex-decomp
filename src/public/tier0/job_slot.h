#pragma once
#include "tier0/job_types.h"

namespace EngineJobs
{
struct Job
{
    void* context;
    Callback callback;
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
static_assert(sizeof(Job) == 64, "Job slot size");

static_assert(offsetof(Job, state) == 0x20, "Job state offset");
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 JT_AllocateJob();
}
