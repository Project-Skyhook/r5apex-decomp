#include "tier0/index_bits.h"
#include "tier0/job_wait.h"

extern "C" double g_JobStart_1666ED2D0;
extern "C" double Plat_FloatTime_140466C00();

// @decomp va=0x1402365b0 symbol=Job_CompleteOrTimedOut status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Job_CompleteOrTimedOut(u32 job)
{
    const u32 expected = IndexOps::ThroughSimd(job) & 0xffffc000u;

    const u64 state = g_Jobs_167EE3E20[IndexOps::ThroughSimd(job) & 0xfffu].state;
    const u32 generation = static_cast<u32>(state >> 32) & 0xffffc000u;
    if (IndexOps::ThroughCarry(generation) != expected)
        return true;
    return Plat_FloatTime_140466C00() - g_JobStart_1666ED2D0 > 0.1f;
}
