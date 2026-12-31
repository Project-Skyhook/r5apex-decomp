// Source Engine filesystem: CBaseFileSystem::WaitForMounts implementation.
#include "mount_wait.h"

namespace MountWait {
using namespace FileSystemMounts;

struct FileSystem {
    u8 pad[0x298];
    Mount** mounts;
    u64 storage[2];
    int count;
};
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
