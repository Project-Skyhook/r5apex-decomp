// Source Engine filesystem: CBaseFileSystem::WaitForMounts implementation.
#include "tier0/platform.h"

namespace MountWait {
struct Mount {
    int state;
    bool pending;
};
struct FileSystem {
    u8 pad[0x298];
    Mount** mounts;
    u64 storage[2];
    int count;
};
using Predicate = bool (*)(Mount*);
extern "C" int g_MountJob_14171A9B0;
extern "C" bool g_WaitingForMounts_1671061C7;
extern "C" void WaitForMount_140399F00(Mount*);
extern "C" bool IsMountDone_140399EC0(Mount*);
extern "C" bool CompleteMount_140399E10();
extern "C" void WaitForJob_14045BF20(int, u64, u64);
extern "C" bool HelpWithJobs_14045BAC0(Predicate, Mount*, u64, u64);
extern "C" void HelpWithJobsOrSleep_14045A1D0(Predicate, Mount*, u64, u64, void*, bool);
}
using namespace MountWait;

// @decomp va=0x140380100 symbol=BaseFileSystem_WaitForMounts_380100 status=cleaned name=CBaseFileSystem::WaitForMounts subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void BaseFileSystem_WaitForMounts_380100(FileSystem* fs, Mount* request)
{
    if (request)
        return WaitForMount_140399F00(request);
    for (int i = 0; i < fs->count; ++i)
    {
        Mount* mount = fs->mounts[i];
        g_WaitingForMounts_1671061C7 = true;
        WaitForJob_14045BF20(g_MountJob_14171A9B0, 0, ~0ull);
        if (!HelpWithJobs_14045BAC0(IsMountDone_140399EC0, mount, ~0ull, 0))
            HelpWithJobsOrSleep_14045A1D0(IsMountDone_140399EC0, mount, ~0ull, 0, nullptr, true);
        CompleteMount_140399E10();
        mount->pending = false;
        g_WaitingForMounts_1671061C7 = false;
    }
}
