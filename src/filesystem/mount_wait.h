#pragma once

#include "tier0/job_wait.h"

namespace FileSystemMounts
{
struct Mount
{
    int state;
    bool pending;
};

using Predicate = bool (*)(Mount*);

extern "C" u32 g_MountJob_14171A9B0;
extern "C" bool g_WaitingForMounts_1671061C7;
extern "C" void WaitForMount_140399F00(Mount* mount);
extern "C" bool IsMountDone_140399EC0(Mount* mount);
extern "C" bool CompleteMount_140399E10();
extern "C" bool HelpWithJobs_14045BAC0(Predicate predicate, Mount* mount, u64 mask1, u64 mask2);
extern "C" void HelpWithJobsOrSleep_14045A1D0(
    Predicate predicate, Mount* mount, u64 mask1, u64 mask2, void* context, bool canSleep);
}
