#pragma once
#include "tier0/platform.h"

namespace EngineJobs
{
using Callback = void (*)();
struct JobType
{
    Callback run;
    void* data;
    void* context;
    u64 stack;
    const char* label;
    u64 flags;
    unsigned count;
    bool serial;
    byte pad[11];
    u64 budget;
    byte tail[56];
};

struct JobSystem
{
    byte data[0x44ec];
    struct Limits
    {
        unsigned minimum, maximum;
        byte rest[120];
    } limits[64];
};
static_assert(sizeof(JobType) == 0x80, "Job type size");
static_assert(sizeof(JobSystem::Limits) == 0x80, "Job limit stride");
}
