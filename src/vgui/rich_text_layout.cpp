// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VirtualObj { void** methods; };
extern "C" {
    extern VirtualObj* g_pVGuiSurface_1404DC760;
    extern VirtualObj g_CmdLine_1404DC760;
    extern u8 g_bCmdLineReady_1404DC760;
    extern void* g_pScreenRef_1404DC760;
}
static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}
}

// @decomp va=0x1404dc760 size=203 status=cleaned symbol=RichTextCommon__vfunc_290_1404DC760
extern "C" DECOMP_NOINLINE void RichTextCommon__vfunc_290_1404DC760(u8* self, s32* outX, s32* outY) {
    *outX = *reinterpret_cast<s32*>(self + 0x380) + *reinterpret_cast<s32*>(self + 0x30C);
    s32 sw, sh;
    reinterpret_cast<void (*)(void*, s32*, s32*)>(
        VT(g_pVGuiSurface_1404DC760)[0x1B0 / 8])(g_pVGuiSurface_1404DC760, &sw, &sh);
    VirtualObj* cmdLine = !g_bCmdLineReady_1404DC760 ? nullptr : &g_CmdLine_1404DC760;
    if (reinterpret_cast<s32 (*)(void*, const char*)>(VT(cmdLine)[0x58 / 8])(cmdLine, "-tools") == 0 &&
        *reinterpret_cast<s32*>(static_cast<u8*>(g_pScreenRef_1404DC760) + 0x6C) != 0) {
        s32 minVal = *reinterpret_cast<s32*>(self + 0x324);
        s32 scaled = (*reinterpret_cast<s32*>(self + 0x320) * sh) / 1080;
        *outY += (scaled < minVal) ? minVal : scaled;
        return;
    }
    s32 fh = reinterpret_cast<s32 (*)(void*, s32)>(
        VT(g_pVGuiSurface_1404DC760)[0x2C0 / 8])(g_pVGuiSurface_1404DC760, *reinterpret_cast<s32*>(self + 0x314));
    fh += *reinterpret_cast<s32*>(self + 0x384);
    _ReadWriteBarrier();
    *outY += fh;
}
