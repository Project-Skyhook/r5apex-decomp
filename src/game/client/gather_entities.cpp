#include <cassert>
// @decomp-remove-flags /GT
// @decomp-flags /GA
// Client entities: dispatches parallel entity-list gather job, copies packed records, and enqueues follow-up job.
#include "tier0/platform.h"
#include "tier0/job_slot.h"
#include "tier0/job_wait.h"
#include "tier0/job_tls.h"
#include <intrin.h>
#include <string.h>

namespace
{

struct ConVarParent
{
    u8 pad00[0x6C];
    s32 m_nValue;
};

struct GatherContext
{
    void* ptr0;
    void* ptr8;
    u64 pad10;
    u32 count;
};

struct Record24
{
    u64 a;
    u8* b;
    u64 c;
};

struct AuxItem
{
    u8* ptr;
    s32 bucket;
    u32 pad;
};

struct GatherState
{
    u32 count;
    u8 pad04[0x2C];
    GatherContext* ctx;
    u8 pad38[0x10000];
    Record24 records[8192];
    u16 slotIndices[8192];
    u16 slotCounts[8192];
    u8 pad48038[0x10];
    AuxItem auxItems[8192];
    u16 auxStarts[8192];
    u16 auxCounts[8192];
};

static_assert(offsetof(GatherState, ctx) == 0x30, "ctx");
static_assert(offsetof(GatherState, records) == 0x10038, "records");
static_assert(offsetof(GatherState, slotIndices) == 0x40038, "slotIndices");
static_assert(offsetof(GatherState, slotCounts) == 0x44038, "slotCounts");
static_assert(offsetof(GatherState, auxItems) == 0x48048, "auxItems");
static_assert(offsetof(GatherState, auxStarts) == 0x68048, "auxStarts");
static_assert(offsetof(GatherState, auxCounts) == 0x6C048, "auxCounts");

struct BatchHeader
{
    u16 tag;
    u16 stride;
    u16 count;
    u8 type;
    u8 pad7;
    s32 flag;
};

struct PendingBatch
{
    u32 count;
    u16 tag;
    u16 pad;
    BatchHeader* ptr;
};

struct JobTypeDesc
{
    u8 pad00[0x1C];
    u32 batchSize;
    u8 pad20[0x60];
};

extern "C"
{
    extern u8 g_GatherJobType_168160A57;
    extern u8 g_FollowupJobType_168590B3A;
    extern void* g_GlobalPtr0_14D415278;
    extern u64 g_GlobalZero0_14D415280;
    extern u64 g_GlobalZero1_14D415288;
    extern u32 g_GlobalCount0_14D415290;
    extern void* g_GlobalPtr1_14D44BB88;
    extern void* g_GlobalPtr2_14D44BB90;
    extern u64 g_GlobalZero2_14D44BB98;
    extern u32 g_GlobalCount1_14D44BBA0;
    extern JobTypeDesc g_JobTypes_167EE1E10[];
    extern ConVarParent* g_ParallelCvar_1422DFDF8;
    extern u64 g_WorkerMasks_167F4C940[];
    extern u8* g_BucketBase_14D4E6D68;
    extern void (*g_PostSortFn_14D415210)(void*, s64);
    extern void (*g_PostFinishFn_14D415208)(GatherContext*);
    extern PendingBatch g_PendingBatch_1694B44C0;
    extern u32 g_BatchCaps_14131ADB0[];
    extern BatchHeader* (*g_AllocBatchFn_14C1DF350)(u32, u8);

    u32 AllocJob_14045CDF0();
    void WakeJob_14045A8A0(EngineJobs::Job*, u32);
    void SignalWorkers_14045A700(u8, u64);
    void EnqueueJob_14045A9D0(u8, u32);
    void RunSerial_14075F820(GatherState*, u32, u64);
    bool HelpWait_14045BAC0(void*, void*, u64, u64);
    void WaitPred_14075FCB0();
    void PushBucket_1401E97E0(void*, u8**);
    void CompleteJob_14045B310(u32, EngineJobs::Job*);
    u32 DispatchFollowup_14045D0B0(u8, u32, u32, void*, u64, bool, u32);
}

} // namespace

// @decomp va=0x14075fcc0 symbol=GatherEntities_14075FCC0 status=cleaned name=sub_14075fcc0 subsys=client_entities
extern "C" u32 GatherEntities_14075FCC0(
    GatherState* state, u8 batchType, bool runPost, Record24* outBuf,
    Record24** outEnds, Record24** outActive, u32* __restrict outActiveCount)
{
    u8 jobType = g_GatherJobType_168160A57;
    assert(jobType < 64 && state->count <= 8192);
    GatherContext* ctx = state->ctx;
    g_GlobalPtr0_14D415278 = ctx->ptr0;
    g_GlobalZero1_14D415288 = 0;
    g_GlobalCount0_14D415290 = ctx->count;
    g_GlobalZero0_14D415280 = 0;
    g_GlobalPtr1_14D44BB88 = ctx->ptr8;
    g_GlobalZero2_14D44BB98 = 0;
    g_GlobalCount1_14D44BBA0 = ctx->count;
    g_GlobalPtr2_14D44BB90 = ctx->ptr8;

    u32 batchSize = g_JobTypes_167EE1E10[jobType].batchSize;
    u32 slot = AllocJob_14045CDF0();
    EngineJobs::Job* job = &EngineJobs::g_Jobs_167EE3E00[slot];
    u32 gen = static_cast<u32>(job->state >> 32) & 0xFFFFF000u;
    job->batchSize = batchSize;
    job->reserved3c = 0;
    u32 handle = slot | gen | 0x3000u;
    job->context = nullptr;
    job->argument = state;
    job->queue = jobType;
    job->flags = 2;
    job->reserved = 0;
    job->count = 1;
    job->parent = 0;
    job->end = 0;
    job->next = nullptr;
    job->counter = (static_cast<u64>(handle & 0xFFFFC100u) << 40) | 0x1000000000000ull;

    u16* slots = state->slotIndices;
    memset(slots, 0xFF, 2ull * state->count);
    u64 total = state->count;
    if (g_ParallelCvar_1422DFDF8->m_nValue)
    {
        if (static_cast<u32>(total))
        {
            u32 jobIdx = handle & 0xFFFu;
            EngineJobs::Job* j = &EngineJobs::g_Jobs_167EE3E00[jobIdx];
            u64 prev = static_cast<u64>(_InterlockedExchangeAdd64(reinterpret_cast<volatile s64*>(&j->counter), total << 24));
            u32 doneCnt = static_cast<u32>((prev >> 24) & 0xFFFFFF);
            if (doneCnt == 0)
            {
                EnqueueJob_14045A9D0(j->queue, jobIdx);
                u8 q = j->queue;
                assert(q < 64);
                u32 wake = (g_WorkerMasks_167F4C940[g_JobThreadIndex] & (1ull << q)) ? (static_cast<u32>(total) - 1) : static_cast<u32>(total);
                if (wake)
                    SignalWorkers_14045A700(q, wake);
            }
            else if (static_cast<u32>(prev & 0xFFFFFF) == doneCnt)
            {
                WakeJob_14045A8A0(j, handle);
            }
            else
            {
                SignalWorkers_14045A700(j->queue, total);
            }
        }
    }
    else if (static_cast<u32>(total))
    {
        RunSerial_14075F820(state, 0, total);
    }

    u32 activeCount = 0;
    Record24* cursor = outBuf;
    u32 idx = 0;
    if (state->count != 0)
    {
        do
        {
            u16 startIdx = state->slotIndices[idx];
            if (startIdx == 0xFFFF)
            {
                u16* slotPtr = &slots[idx];
                do
                {
                    u64 mask = 1ull << g_GatherJobType_168160A57;
                    HelpWait_14045BAC0(reinterpret_cast<void*>(WaitPred_14075FCB0), slotPtr, mask, mask);
                    startIdx = state->slotIndices[idx];
                } while (startIdx == 0xFFFF);
            }

            u32 cnt = state->slotCounts[idx];
            memmove(cursor, &state->records[startIdx], 24ull * cnt);
            Record24* endPtr = cursor + cnt;
            for (; cursor != endPtr; ++cursor)
            {
                if (cursor->b)
                {
                    *reinterpret_cast<s32*>(cursor->b + 8) = -2;
                    outActive[activeCount++] = cursor;
                }
            }
            cursor = endPtr;
            outEnds[idx] = endPtr;

            u32 auxStart = state->auxStarts[idx];
            u32 auxCnt = state->auxCounts[idx];
            for (u32 k = 0; k != auxCnt; ++k)
            {
                AuxItem* item = &state->auxItems[k + auxStart];
                u8* ptr = item->ptr;
                if (*reinterpret_cast<u64*>(ptr + 152))
                    PushBucket_1401E97E0(g_BucketBase_14D4E6D68 + 456 + 32ll * item->bucket, &ptr);
            }
            ++idx;
        } while (idx != state->count);
    }

    EngineJobs::Job* finJob = &EngineJobs::g_Jobs_167EE3E00[handle & 0xFFFu];
    finJob->flags = 1;
    u64 finNext = static_cast<u64>(_InterlockedExchangeAdd64(reinterpret_cast<volatile s64*>(&finJob->counter), static_cast<s64>(0xFFFF000000000000ull))) - 0x1000000000000ull;
    if ((((finNext & 0xFFFFFF) ^ (finNext >> 24)) & 0x3FFFFFFF) == 0)
        CompleteJob_14045B310(handle, finJob);

    WaitForJob_14045BF20(handle, 0, static_cast<u64>(-1));

    if (runPost && activeCount)
    {
        g_PostSortFn_14D415210(outBuf, cursor - outBuf);
        g_PostFinishFn_14D415208(ctx);
    }

    *outActiveCount = activeCount;
    u32 batchCnt = g_PendingBatch_1694B44C0.count;
    if (batchCnt)
    {
        u32 cap = g_BatchCaps_14131ADB0[batchType];
        batchCnt = (cap < batchCnt) ? cap : batchCnt;
        BatchHeader* hdr = g_AllocBatchFn_14C1DF350(48 * batchCnt + 16, 120);
        hdr->tag = g_PendingBatch_1694B44C0.tag;
        hdr->stride = 48;
        hdr->count = static_cast<u16>(batchCnt);
        hdr->flag = -1;
        hdr->type = batchType;
        g_PendingBatch_1694B44C0.ptr = hdr;
        memset(&g_PendingBatch_1694B44C0, 0, 8);
    }
    else
    {
        g_PendingBatch_1694B44C0.ptr = nullptr;
    }

    u8 followType = g_FollowupJobType_168590B3A;
    return DispatchFollowup_14045D0B0(
        followType, 0, 0, outActive, activeCount, false, g_JobTypes_167EE1E10[followType].batchSize);
}
