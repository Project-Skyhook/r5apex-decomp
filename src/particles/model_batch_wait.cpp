#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct RenderModelBatch
{
    void* instances;
    int completion;
};
using CompletionPredicate = bool (*)();
extern "C" bool ParticleRender_IsValidState();
extern "C" bool Help_14045BAC0(CompletionPredicate, void*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(CompletionPredicate, void*, u64, u64, void*, bool);
extern "C" RenderModelBatch* g_WaitingModelBatch_1694B4508;
}

// @decomp va=0x140af9910 symbol=WaitForModelBatch_140AF9910 status=cleaned name=sub_140af9910 subsys=particles
extern "C" DECOMP_NOINLINE void WaitForModelBatch_140AF9910(RenderModelBatch* batch)
{
    if (batch->completion == -2)
    {
        g_WaitingModelBatch_1694B4508 = batch;
        _ReadWriteBarrier();
        if (!Help_14045BAC0(ParticleRender_IsValidState, nullptr, ~u64(0), 0))
            HelpOrSleep_14045A1D0(ParticleRender_IsValidState, nullptr, ~u64(0), 0, nullptr, true);
    }
}
