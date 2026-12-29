// Source Engine materialsystem: CMaterialSystem::WaitForMaterialThread implementation.
#include "tier0/platform.h"

namespace
{
struct RenderThreadState
{
    u8 padding[0x6c];
    int mode;
};
extern "C" RenderThreadState* g_RenderThreadState_141985BE8;
extern "C" u32 g_RenderJob_14171A9D8;
extern "C" void WaitForJob_14045BF20(u32, u64, u64);
struct RenderLock { void* state; };
extern "C" RenderLock g_CS_16717fcc0;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(RenderLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(RenderLock*);
}

// @decomp va=0x1403ca550 symbol=WaitForMaterialThread_1403CA550 status=cleaned name=CMaterialSystem::WaitForMaterialThread subsys=rendering
extern "C" DECOMP_NOINLINE void WaitForMaterialThread_1403CA550(void*)
{
    switch (g_RenderThreadState_141985BE8->mode)
    {
    case 2:
        WaitForJob_14045BF20(g_RenderJob_14171A9D8, 0, ~0ULL);
        return;
    case 3:
        AcquireSRWLockExclusive(&g_CS_16717fcc0);
        ReleaseSRWLockExclusive(&g_CS_16717fcc0);
        return;
    }
}

