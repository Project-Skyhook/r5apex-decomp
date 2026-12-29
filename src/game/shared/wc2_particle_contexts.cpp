// Source Engine game/shared: C_OP_WorldTraceConstraint::InitializeTraceScratch and C_INIT_PositionWarp::InitializePositionWarpContext helpers.
#include "tier0/platform.h"

namespace
{
struct TraceConstraint
{
    u8 pad_00[0x70];
    s32 collisionMode;
};

struct ParticleAllocation
{
    u8 pad_00[0xa0];
    s32 maxParticles;
};

struct TraceScratch
{
    s32* traceIndices;
    void* queryData;
};

struct ParticleSystem
{
    u8 pad_00[0x1a0];
    void*** query;
};

using TraceDataInit = void (*)(void*, void*, s64);

struct PositionWarpTiming
{
    u8 pad_00[0x50];
    s32 frame;
};

#pragma pack(push, 4)
struct PositionWarpContext
{
    s32 frame;
    u32 tick;
    u32 subTick;
};
#pragma pack(pop)
}

extern "C" ParticleSystem* volatile g_ParticleSystem_14D4E6D68;

// @decomp va=0x140aaa100 symbol=InitializeTraceScratch_140AAA100 status=cleaned name=C_OP_WorldTraceConstraint::InitializeTraceScratch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeTraceScratch_140AAA100(
    const TraceConstraint* constraint, const ParticleAllocation* collection, TraceScratch* scratch)
{
    volatile TraceScratch* output = scratch;
    if (constraint->collisionMode == 0)
    {
        s32* indices = reinterpret_cast<s32*>(scratch + 1);
        output->traceIndices = indices;
        auto* queryStorage = reinterpret_cast<s32*>(scratch) + (static_cast<s64>(collection->maxParticles) + 4);
        auto* system = g_ParticleSystem_14D4E6D68;
        output->queryData = queryStorage;
        const s64 count = collection->maxParticles;
        auto query = system->query;
        reinterpret_cast<TraceDataInit>((*query)[12])(query, indices, count);
    }
    else
    {
        output->queryData = nullptr;
    }
}

// @decomp va=0x140ab7640 symbol=InitializePositionWarpContext_140AB7640 status=cleaned name=C_INIT_PositionWarp::InitializePositionWarpContext subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializePositionWarpContext_140AB7640(
    const void*, const PositionWarpTiming* timing, PositionWarpContext* context)
{
    context->frame = timing->frame;
    context->tick = 0;
    context->subTick = 0;
}
