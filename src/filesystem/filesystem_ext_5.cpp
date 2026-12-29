// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from fr1_wait_for_mount.cpp ---
namespace src_u0 {
// Source Engine filesystem: WaitForMount implementation.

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
} // namespace src_u0

// --- Merged from fr1_zip_delete.cpp ---
namespace src_u1 {
// Source Engine filesystem: CZip::vfunc_19 (Zip_Delete) implementation.

namespace
{
struct Zip
{
    const void* methods;
    byte data[0xA0];
};
extern "C" const void* g_ZipVTable_141356BE0[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void DestroyZipStorage_14038F530(void*);
extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x140391e90 symbol=Zip_Delete_140391E90 status=cleaned name=CZip::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Zip* Zip_Delete_140391E90(Zip* zip, unsigned flags)
{
    zip->methods = g_ZipVTable_141356BE0;
    Clear_14119FFD0(zip, 0, sizeof(*zip));
    DestroyZipStorage_14038F530(zip->data);
    if (flags & 1)
        FreeStorage_14117FCF0(zip, sizeof(*zip));
    return zip;
}
} // namespace src_u1
