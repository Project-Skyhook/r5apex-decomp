// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct VirtualObj
{
    void** vtbl;
};

extern "C" VirtualObj* g_pVGuiPanel_14D40B3C0;

static FORCEINLINE void** VT(void* p)
{
    return *reinterpret_cast<void***>(p);
}
}

// @decomp va=0x1404a1940 size=183 status=cleaned subsys=vgui_and_input symbol=FocusNavGroup_SetPanel_1404A1940
extern "C" DECOMP_NOINLINE void FocusNavGroup_SetPanel_1404A1940(u8* selfInput, VirtualObj* panelInput)
{
    auto* self = PointerOps::ThroughCarry(selfInput);
    VirtualObj* panel = panelInput;
    void* vp = PointerOps::ThroughSimd(panel) ? reinterpret_cast<void* (*)(void*)>(VT(panel)[0])(panel) : nullptr;
    u64 curH = *reinterpret_cast<u64*>(self + 8);
    void* curVp = (curH != 0xFFFFFFFFFFFFFFFFULL && g_pVGuiPanel_14D40B3C0)
        ? reinterpret_cast<void* (*)(void*, u64)>(VT(g_pVGuiPanel_14D40B3C0)[0x98 / 8])(g_pVGuiPanel_14D40B3C0, curH)
        : nullptr;
    if (vp == curVp)
        return;
    u64 newH = vp
        ? reinterpret_cast<u64 (*)(void*, void*)>(VT(g_pVGuiPanel_14D40B3C0)[0x90 / 8])(g_pVGuiPanel_14D40B3C0, vp)
        : 0xFFFFFFFFFFFFFFFFULL;
    *reinterpret_cast<u64*>(self + 8) = newH;
    void* out = (newH != 0xFFFFFFFFFFFFFFFFULL && g_pVGuiPanel_14D40B3C0)
        ? reinterpret_cast<void* (*)(void*, u64)>(VT(g_pVGuiPanel_14D40B3C0)[0x98 / 8])(g_pVGuiPanel_14D40B3C0, newH)
        : nullptr;
    reinterpret_cast<void (*)(void*, void*, bool)>(VT(self)[0x58 / 8])(self, out, true);
}
