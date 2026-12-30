#include "tier0/platform.h"
#include <intrin.h>

namespace
{
#pragma pack(push, 4)
struct State
{
    byte pad00[0x14c];
    u64 token;
    byte pad154[0x8];
    bool active;
};
#pragma pack(pop)
struct JobSlot
{
    u64 handle;
    byte pad[56];
};
extern "C" JobSlot g_Jobs_167EE3E20[];
extern "C" u64 g_PendingJob_1418079F8;
extern "C" void WaitForJob_14045BF20(u64, u64, u64);

static FORCEINLINE void WaitForPendingJob()
{
    u64 job = g_PendingJob_1418079F8;
    if (u32(job))
    {
        u64 entry = g_Jobs_167EE3E20[job & 0xfff].handle;
        u32 generation = u32(entry >> 32);
        u32 id = u32(job);
        generation = _mm_cvtsi128_si32(_mm_cvtsi32_si128(generation & 0xffffc000));
        if (generation == (id & 0xffffc000))
            WaitForJob_14045BF20(job, 0, ~0ull);
    }
}
}

// @decomp va=0x1402d3e70 symbol=Network_ResetPendingJob status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_ResetPendingJob(State* state)
{
    WaitForPendingJob();
    state->active = false;
    state->token = ~0ull;
}

// @decomp va=0x1402bbe20 symbol=Network_WaitForPendingJob status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_WaitForPendingJob()
{
    WaitForPendingJob();
}

namespace
{
struct Connection
{
    State state;
    byte reserved[0x34a28 - sizeof(State)];
};
struct SplitScreenManager
{
    struct Methods
    {
        void* slots[5];
        int (*Current)(SplitScreenManager*);
    }* methods;
    byte pad[8];
    Connection connections[2];
};
extern "C" SplitScreenManager g_Manager_14180A080;
}

// @decomp va=0x1402c1fb0 symbol=Network_ClearCurrentJob status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_ClearCurrentJob()
{
    int index = g_Manager_14180A080.methods->Current(&g_Manager_14180A080);
    State& state = g_Manager_14180A080.connections[index].state;
    if (u32(state.token) != ~0u)
    {
        WaitForPendingJob();
        state.active = false;
        state.token = ~0ull;
    }
}
