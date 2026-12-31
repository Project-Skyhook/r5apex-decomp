#pragma once

#include "tier0/platform.h"

namespace EngineJobs
{
struct JobSlot
{
    u64 state;
    byte reserved[0x38];
};

static_assert(sizeof(JobSlot) == 0x40, "Job slot stride");
}

extern "C" EngineJobs::JobSlot g_Jobs_167EE3E20[];
extern "C" void WaitForJob_14045BF20(u32 job, u64 helpMask, u64 timeout);
