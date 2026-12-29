// Source Engine materialsystem: WaitForQueuedRender implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using WaitPredicate = bool (*)();
extern "C" bool Help_14045BAC0(WaitPredicate, void*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(WaitPredicate, void*, u64, u64, void*, bool);
extern "C" bool RenderQueue_IsEmpty();
extern "C" volatile long g_RenderWaitPending_1635A7290;
extern "C" u32 g_RenderWaitFinished_1635A7288;
extern "C" u32 g_RenderWaitIssued_1635A728C;
}

// @decomp va=0x1403dee10 symbol=WaitForQueuedRender_1403DEE10 status=cleaned name=WaitForQueuedRender subsys=rendering
extern "C" DECOMP_NOINLINE void WaitForQueuedRender_1403DEE10()
{
    if (g_RenderWaitIssued_1635A728C == g_RenderWaitFinished_1635A7288)
        return;

    _InterlockedExchange(&g_RenderWaitPending_1635A7290, 1);
    if (g_RenderWaitIssued_1635A728C == g_RenderWaitFinished_1635A7288)
    {
        _InterlockedExchange(&g_RenderWaitPending_1635A7290, 0);
        return;
    }

    if (!Help_14045BAC0(RenderQueue_IsEmpty, nullptr, ~0ULL, 0))
        HelpOrSleep_14045A1D0(RenderQueue_IsEmpty, nullptr, ~0ULL, 0, nullptr, true);
}

