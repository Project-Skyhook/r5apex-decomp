// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/index_bits.h"

namespace
{
struct PanelInterface { void** vtbl; };
extern "C" PanelInterface* g_PanelManager_14D40B358;
extern "C" void InternSymbol_14047FE40(u16*, const char*);
static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }

static FORCEINLINE u64 PanelHandle(u8* panel)
{
    u64 handle = reinterpret_cast<u64 (*)(u8*)>(VT(panel)[0])(panel);
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(handle));
}
}

// @decomp va=0x1404c89f0 size=244 status=cleaned name=Panel_SetEmbeddedTarget subsys=vgui_and_input symbol=Panel_SetEmbeddedTarget_1404C89F0
extern "C" DECOMP_NOINLINE void Panel_SetEmbeddedTarget_1404C89F0(u8* self, PanelInterface* target)
{
    *reinterpret_cast<PanelInterface**>(self + 0x90) = target;
    if (target)
    {
        const char* name = reinterpret_cast<const char* (*)(PanelInterface*)>(target->vtbl[0x38 / 8])(target);
        InternSymbol_14047FE40(reinterpret_cast<u16*>(self + 0x138), name);
        s32 x, y, w, h;
        reinterpret_cast<void (*)(PanelInterface*, s32*, s32*, s32*, s32*)>(target->vtbl[0x28 / 8])(target, &x, &y, &w, &h);
        PanelInterface* ip = g_PanelManager_14D40B358;
        void** methods = ip->vtbl;
        u64 vp = PanelHandle(self);
        reinterpret_cast<void (*)(PanelInterface*, u64, s32, s32, s32, s32)>(methods[0xB8 / 8])(ip, vp, x, y, w, h);
        auto** selfMethods = VT(self);
        s32 flagInput = reinterpret_cast<s32 (*)(PanelInterface*)>(target->vtbl[0x48 / 8])(target);
        s32 flag = IndexOps::ThroughSimd(flagInput);
        _ReadWriteBarrier();
        reinterpret_cast<void (*)(u8*, s32)>(selfMethods[0x280 / 8])(self, flag);
    }
    else
    {
        *reinterpret_cast<u16*>(self + 0x138) = 0xFFFF;
        PanelInterface* ip = g_PanelManager_14D40B358;
        void** methods = ip->vtbl;
        u64 vp = PanelHandle(self);
        reinterpret_cast<void (*)(PanelInterface*, u64, s32, s32, s32, s32)>(methods[0xB8 / 8])(ip, vp, 0, 0, 0, 0);
    }
}
