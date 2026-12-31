// @decomp-ltcg
#include "tier0/job_slot.h"

namespace
{
using EngineJobs::Job;
using EngineJobs::JobSystem;

struct ConVarObj
{
    u8 pad[0x6c];
    u32 intVal;
};

struct BucketRow
{
    volatile u32 count;
    u8 pad[0x40000];
};
static_assert(sizeof(BucketRow) == 0x40004, "BucketRow");

struct PendingCounters
{
    u32 a;
    u32 b;
    u32 c;
};

extern "C"
{
    extern ConVarObj* g_pCvar_1423307C8;
    extern bool g_bFlag_141720779;
    extern u32 g_bActive_1655B4770;
    extern BucketRow g_Buckets_164EF4700[28];
    extern u8 g_JobType_14D4D9697;
    extern JobSystem g_JobSys_167EDD940;
    extern PendingCounters g_Pending_164C7F7A4;
    extern u32 g_CurrentJob_164E140B0;
}
}

// @decomp va=0x140912cf0 symbol=InitClientJobBatch_140912CF0 status=cleaned name=InitClientJobBatch subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientJobBatch_140912CF0()
{
    u32 mask = g_bFlag_141720779 ? 3u : 2u;
    g_bActive_1655B4770 = (g_pCvar_1423307C8->intVal & mask) != 0;

    for (size_t i = 0; i < 28; ++i)
        g_Buckets_164EF4700[i].count = 0;

    u8 jobType = g_JobType_14D4D9697;
    u32 minBatch = g_JobSys_167EDD940.limits[jobType].minimum;
    u32 slot = EngineJobs::JT_AllocateJob();
    Job* job = &EngineJobs::g_Jobs_167EE3E00[slot];

    g_Pending_164C7F7A4.a = 0;
    g_Pending_164C7F7A4.b = 0;
    g_Pending_164C7F7A4.c = 0;

    u32 gen = (u32)(job->state >> 32) & 0xfffff000u;
    job->batchSize = minBatch;
    u32 handle = gen | slot | 0x3000u;
    job->reserved3c = 0;
    u64 counter = ((((u64)handle) & 0xffffffffffffc100ull) << 40) | 0x1000000000000ull;
    job->context = nullptr;
    job->argument = nullptr;
    job->reserved = 0;
    job->end = 0;
    job->next = nullptr;
    job->counter = counter;
    job->queue = jobType;
    job->flags = 2;
    *reinterpret_cast<u64*>(&job->count) = 1ull;
    g_CurrentJob_164E140B0 = handle;
}
