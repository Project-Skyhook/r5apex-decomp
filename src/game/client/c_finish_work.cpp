#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Work { u8 reserved[0x70]; };
struct Job
{
    u8 reserved[0x11];
    bool finished;
    u8 reserved12[0x1e];
    s64 state;
    u8 reserved38[8];
};
extern "C" u32 g_Count_164C7CA88;
extern "C" void* g_Items_164C7CAA0;
extern "C" u32 g_Handle_164E140B0;
extern "C" Job g_Jobs_167EE3E00[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Process_140912E80(Work*);
extern "C" void Complete_14045B310(u32, Job*);
extern "C" void Wait_14045BF20(u32, int, u64);
}

// @decomp va=0x140912f50 symbol=FinishClientWork_140912F50 status=cleaned name=FinishClientWork subsys=client_entities
extern "C" DECOMP_NOINLINE void FinishClientWork_140912F50()
{
    Clear_14119FFD0(g_Items_164C7CAA0, 0, size_t(g_Count_164C7CA88) * 8);
    Work work;
    Clear_14119FFD0(&work, 0, sizeof(work));
    Process_140912E80(&work);
    u32 handle = g_Handle_164E140B0;
    Job& job = g_Jobs_167EE3E00[handle & 4095];
    job.finished = true;
    const s64 decrement = -(1LL << 48);
    u64 state = _InterlockedExchangeAdd64(&job.state, decrement) + u64(decrement);
    if (!(((state & 0xffffff) ^ (state >> 24)) & 0x3fffffff))
        Complete_14045B310(handle, &job);
    Wait_14045BF20(g_Handle_164E140B0, 0, ~0ull);
    Process_140912E80(&work);
}
