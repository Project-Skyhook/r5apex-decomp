// Source Engine filesystem: WaitForMount implementation.
#include "tier0/platform.h"

namespace
{
struct Mount
{
    int state;
    bool pending;
};

using Predicate = bool (*)(Mount*);
extern "C" int g_MountJob_14171A9B0;
extern "C" bool g_WaitingForMounts_1671061C7;
extern "C" bool IsMountDone_140399EC0(Mount*);
extern "C" bool CompleteMount_140399E10();
extern "C" void WaitForJob_14045BF20(int, u64, u64);
extern "C" bool HelpWithJobs_14045BAC0(Predicate, Mount*, u64, u64);
extern "C" void HelpWithJobsOrSleep_14045A1D0(Predicate, Mount*, u64, u64, void*, bool);
}

// @decomp va=0x140399f00 symbol=WaitForMount_140399F00 status=cleaned name=WaitForMount subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void WaitForMount_140399F00(Mount* mount)
{
    g_WaitingForMounts_1671061C7 = true;
    WaitForJob_14045BF20(g_MountJob_14171A9B0, 0, ~0ull);
    if (!HelpWithJobs_14045BAC0(IsMountDone_140399EC0, mount, ~0ull, 0))
        HelpWithJobsOrSleep_14045A1D0(IsMountDone_140399EC0, mount, ~0ull, 0, nullptr, true);
    CompleteMount_140399E10();
    mount->pending = false;
    g_WaitingForMounts_1671061C7 = false;
}
