#include "tier0/pointer_bits.h"

namespace
{
struct VirtualObj { void** methods; };
struct PanelFlags
{
    u32 low : 7;
    u32 needsLayout : 1;
    u32 needsScheme : 1;
    u32 reserved : 2;
    u32 inLayout : 1;
    u32 high : 20;
};
static_assert(sizeof(PanelFlags) == sizeof(u32), "Panel flags size");
struct Panel : VirtualObj
{
    byte pad[0x98 - 8];
    PanelFlags flags;
};
extern "C" VirtualObj* g_PanelManager_14D40B358;
extern "C" void* g_PanelMap_167F4FAF0;
extern "C" void Panel_ApplyScheme_1404C9A80(void*);
static FORCEINLINE void** VT(VirtualObj* self)
{
    return self->methods;
}
static FORCEINLINE s32 Panel_GetChildCount(VirtualObj* self)
{
    VirtualObj* mgr = g_PanelManager_14D40B358;
    if (mgr)
    {
        void** mgrVt = VT(mgr);
        void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
        return reinterpret_cast<s32 (*)(void*, void*)>(mgrVt[0x108 / 8])(mgr, vp);
    }
    return 0;
}
}

// @decomp va=0x1404c9270 size=297 status=cleaned subsys=vgui_and_input name=Panel::InvalidateLayout symbol=Panel_InvalidateLayout_1404C9270
extern "C" DECOMP_NOINLINE void Panel_InvalidateLayout_1404C9270(Panel* self, bool layoutNow, bool reloadScheme)
{
    self->flags.needsLayout = true;
    if (reloadScheme)
    {
        self->flags.needsScheme = true;
        for (s32 i = 0; i < Panel_GetChildCount(self); ++i)
        {
            VirtualObj* mgr = g_PanelManager_14D40B358;
            void** mgrVt = VT(mgr);
            void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
            void* childVp = reinterpret_cast<void* (*)(void*, void*, s32)>(mgrVt[0x110 / 8])(mgr, vp, i);
            VirtualObj* child = reinterpret_cast<VirtualObj* (*)(void*, void*, void*)>(
                mgrVt[0x270 / 8])(mgr, childVp, &g_PanelMap_167F4FAF0);
            if (child)
            {
                reinterpret_cast<void (*)(void*, bool, bool)>(VT(child)[0x240 / 8])(child, layoutNow, true);
            }
        }
        Panel_ApplyScheme_1404C9A80(self);
    }
    if (layoutNow)
    {
        self->flags.inLayout = true;
        PointerOps::ThroughCarry(self)->flags.needsLayout = false;
        reinterpret_cast<void (*)(void*)>(VT(self)[0x458 / 8])(self);
        self->flags.inLayout = false;
        reinterpret_cast<void (*)(void*)>(VT(PointerOps::ThroughCarry(self))[0x28 / 8])(self);
    }
}
