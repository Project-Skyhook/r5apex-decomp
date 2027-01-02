// @decomp-ltcg
#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/job_slot.h"

namespace
{
using EngineJobs::Job;
using EngineJobs::g_Jobs_167EE3E00;
extern "C" u32 JT_TryAllocateJob_14045CF70();
extern "C" void QueueJob_14045A9D0(u8 queueType, u32 jobIdx);
extern "C" void JT_WakeWorkers_14045A700(u8 queueType, u64 count);
}

static DECOMP_NOINLINE u32 JT_TrySubmitJob_14045D1F0(u8 queueType, u32 parentJob, EngineJobs::Callback callback, void* context, u64 count, u8, u32 batchSize)
{
    if (!count)
        return 0x3000;
    const u32 idx = JT_TryAllocateJob_14045CF70();
    if (!idx)
        return 0;
    Job* slot = &g_Jobs_167EE3E00[idx];
    const u32 handle = (static_cast<u32>(slot->state >> 32) & 0xfffff000u) | idx | 0x3000u;
    slot->reserved3c = 0;
    slot->counter = (((static_cast<u64>(handle) & 0xffffc000ull) << 16) | count) << 24;
    slot->batchSize = batchSize;
    if (parentJob != 0)
        _InterlockedExchangeAdd(&g_Jobs_167EE3E00[IndexOps::ThroughSimd(parentJob & 0xfff)].count, 1);
    slot->context = context;
    slot->callback = callback;
    slot->queue = queueType;
    slot->flags = 1;
    slot->reserved = 0;
    slot->count = 1;
    slot->parent = parentJob;
    slot->end = 0;
    slot->next = nullptr;
    _ReadBarrier();
    QueueJob_14045A9D0(IndexOps::ThroughSimd(queueType), idx);
    JT_WakeWorkers_14045A700(queueType, count);
    return handle;
}

namespace
{
struct World
{
    byte pad[0xd0];
    void** items;
    u32 count;
};
struct PhysicsState
{
    byte pad[0x458b];
    u8 queue;
};
struct QueueInfo
{
    u32 batchSize;
    byte pad[124];
};
extern "C" PhysicsState* g_ClientPhysics_1417242E8;
extern "C" PhysicsState* g_ServerPhysics_14172C018;
extern "C" QueueInfo g_Queues_167EE1E2C[];
extern "C" void PreStep_140A88A60(World*);
extern "C" void PreStep_140F631C0(World*);
extern "C" void UpdateItem_140A81590(void*);
extern "C" void CombatSmall_140a87020(void** item, void* context);

static FORCEINLINE void StepItems(World* world, PhysicsState* const& state)
{
    u32 count = world->count;
    if (count > 10)
    {
        const u64 block = *reinterpret_cast<const u64*>(__readgsqword(0x58));
        const u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(12));
        u32 parent = *reinterpret_cast<const u32*>(offset + block);
        u8 queue = state->queue;
        u32 batchSize = g_Queues_167EE1E2C[queue].batchSize;
        // Keep the callback as a parameter when LTCG sees only these two callers.
        const u64 address = reinterpret_cast<u64>(&CombatSmall_140a87020);
        auto job = reinterpret_cast<EngineJobs::Callback>(_rotl64(address, 0));
        if (JT_TrySubmitJob_14045D1F0(queue, parent, job, world->items, count, 0, batchSize))
            return;
    }
    for (u32 i = 0; i < world->count; ++i)
        UpdateItem_140A81590(world->items[i]);
}
}

// @decomp va=0x140a87030 size=165 status=cleaned symbol=PhysWorld_StepItems_140A87030 subsys=physics
extern "C" DECOMP_NOINLINE void PhysWorld_StepItems_140A87030(World** owner)
{
    World* world = *owner;
    PreStep_140A88A60(world);
    StepItems(world, g_ClientPhysics_1417242E8);
}

// @decomp va=0x140f61c40 size=165 status=cleaned symbol=PhysWorld_StepItems_140F61C40 subsys=physics
extern "C" DECOMP_NOINLINE void PhysWorld_StepItems_140F61C40(World** owner)
{
    World* world = *owner;
    PreStep_140F631C0(world);
    StepItems(world, g_ServerPhysics_14172C018);
}
