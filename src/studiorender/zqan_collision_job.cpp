#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Collision { byte pad[0x3e]; u16 handle; };
struct Bounds { float mins[4], maxs[4]; };
struct Update { Collision* collision; u64 reserved; Bounds bounds; };
struct Context
{
    Collision** list;
    Update* updates;
    int consumed;
    long produced;
};
extern "C" void* g_Lock_14D475648;
extern "C" byte g_Partition_14C01BAA0[];
extern "C" void GetBounds_1407F18B0(Collision*, Bounds*);
extern "C" void UpdatePartition_1402EEA50(byte*, u16, float*, float*);
extern "C" __declspec(dllimport) byte TryAcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

// @decomp va=0x1407ee270 symbol=UpdateCollisionJob_1407EE270 status=cleaned name=UpdateCollisionJob subsys=animation
extern "C" DECOMP_NOINLINE void UpdateCollisionJob_1407EE270(Context* ctx, u64 start, u64 count)
{
    for (u64 i = start; i < start + count; ++i)
    {
        int index = _InterlockedExchangeAdd(&ctx->produced, 1);
        GetBounds_1407F18B0(ctx->list[i], &ctx->updates[index].bounds);
        ctx->updates[index].collision = ctx->list[i];
    }
    if (TryAcquireSRWLockExclusive(&g_Lock_14D475648))
    {
        while (ctx->consumed < ctx->produced)
        {
            Update& job = ctx->updates[ctx->consumed];
            if (!job.collision)
                break;
            UpdatePartition_1402EEA50(g_Partition_14C01BAA0, job.collision->handle, job.bounds.mins, job.bounds.maxs);
            ++ctx->consumed;
        }
        ReleaseSRWLockExclusive(&g_Lock_14D475648);
    }
}
