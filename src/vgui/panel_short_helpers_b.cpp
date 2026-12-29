// Short VGUI panel, CSchemeManager, and VPanelWrapper virtual dispatch helpers
#include "tier0/platform.h"

struct PanelInterface
{
    void** methods;
};

// @decomp va=0x1404a27d0 symbol=CaptionGripPanel_vfunc_111_1404A27D0 status=cleaned name=CaptionGripPanel::vfunc_111 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CaptionGripPanel_vfunc_111_1404A27D0(PanelInterface* self, int value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*);
    using Dispatch = void (*)(PanelInterface*, int);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x170 / 8])(self);
    reinterpret_cast<Dispatch>(target->methods[0x378 / 8])(target, value);
}

// @decomp va=0x140523f90 symbol=CSchemeManager_SetLanguage_140523F90 status=cleaned name=CSchemeManager::SetLanguage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSchemeManager_SetLanguage_140523F90(PanelInterface* self, const char* value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*);
    using Dispatch = void (*)(PanelInterface*, const char*);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x90 / 8])(self);
    reinterpret_cast<Dispatch>(target->methods[0xe0 / 8])(target, value);
}

// @decomp va=0x14052c9b0 symbol=VPanelWrapper_vfunc_67_14052C9B0 status=cleaned name=VPanelWrapper::vfunc_67 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_vfunc_67_14052C9B0(PanelInterface* self, void* panel, void* value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*, void*);
    using Dispatch = void (*)(PanelInterface*, void*);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x2b0 / 8])(self, panel);
    reinterpret_cast<Dispatch>(target->methods[0x50 / 8])(target, value);
}

// @decomp va=0x14052ca90 symbol=VPanelWrapper_vfunc_71_14052CA90 status=cleaned name=VPanelWrapper::vfunc_71 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_vfunc_71_14052CA90(PanelInterface* self, void* panel, int value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*, void*);
    using Dispatch = void (*)(PanelInterface*, int);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x2b0 / 8])(self, panel);
    reinterpret_cast<Dispatch>(target->methods[0x78 / 8])(target, value);
}

// @decomp va=0x14052cac0 symbol=VPanelWrapper_vfunc_72_14052CAC0 status=cleaned name=VPanelWrapper::vfunc_72 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_vfunc_72_14052CAC0(PanelInterface* self, void* panel, void* value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*, void*);
    using Dispatch = void (*)(PanelInterface*, void*);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x2b0 / 8])(self, panel);
    reinterpret_cast<Dispatch>(target->methods[0x80 / 8])(target, value);
}

// @decomp va=0x14052caf0 symbol=VPanelWrapper_vfunc_73_14052CAF0 status=cleaned name=VPanelWrapper::vfunc_73 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_vfunc_73_14052CAF0(PanelInterface* self, void* panel, void* value)
{
    using GetTarget = PanelInterface* (*)(PanelInterface*, void*);
    using Dispatch = void (*)(PanelInterface*, void*);
    auto* target = reinterpret_cast<GetTarget>(self->methods[0x2b0 / 8])(self, panel);
    reinterpret_cast<Dispatch>(target->methods[0x88 / 8])(target, value);
}

// @decomp va=0x14049ae80 symbol=Panel_SetAndRepaint_14049AE80 status=cleaned name=shared_vfunc_49ae80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetAndRepaint_14049AE80(PanelInterface* self, u8 value)
{
    using Repaint = void (*)(PanelInterface*);
    *reinterpret_cast<u8*>(reinterpret_cast<u8*>(self) + 0x474) = value;
    reinterpret_cast<Repaint>(self->methods[5])(self);
}

// @decomp va=0x1404a93d0 symbol=Panel_SetAndRepaint_1404A93D0 status=cleaned name=vgui::ImagePanel::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetAndRepaint_1404A93D0(PanelInterface* self, void* value)
{
    using Repaint = void (*)(PanelInterface*);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x280) = value;
    reinterpret_cast<Repaint>(self->methods[5])(self);
}

// @decomp va=0x1404ac270 symbol=Panel_SetAndRepaint_1404AC270 status=cleaned name=shared_vfunc_4ac270 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetAndRepaint_1404AC270(PanelInterface* self, int value)
{
    using Repaint = void (*)(PanelInterface*);
    *reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0x280) = value;
    reinterpret_cast<Repaint>(self->methods[5])(self);
}

// @decomp va=0x1404def10 symbol=Panel_SetAndRepaint_1404DEF10 status=cleaned name=vgui::RichTextCommon::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetAndRepaint_1404DEF10(PanelInterface* self)
{
    using Repaint = void (*)(PanelInterface*);
    *reinterpret_cast<u8*>(reinterpret_cast<u8*>(self) + 0x3a0) = 1;
    reinterpret_cast<Repaint>(self->methods[5])(self);
}

// @decomp va=0x140498910 symbol=Panel_UpdatePair350 status=cleaned name=shared_vfunc_498910 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdatePair350(PanelInterface* self, int x, int y)
{
    auto* pair = reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0x350);
    if (pair[0] != x || pair[1] != y)
    {
        pair[0] = x;
        pair[1] = y;
        using InvalidateLayout = void (*)(PanelInterface*, bool, bool);
        reinterpret_cast<InvalidateLayout>(self->methods[0x240 / 8])(self, false, false);
    }
}

// @decomp va=0x140498940 symbol=Panel_UpdatePair358 status=cleaned name=shared_vfunc_498940 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdatePair358(PanelInterface* self, int x, int y)
{
    auto* pair = reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0x358);
    if (pair[0] != x || pair[1] != y)
    {
        pair[0] = x;
        pair[1] = y;
        using InvalidateLayout = void (*)(PanelInterface*, bool, bool);
        reinterpret_cast<InvalidateLayout>(self->methods[0x240 / 8])(self, false, false);
    }
}

// @decomp va=0x140498970 symbol=Panel_UpdatePair360 status=cleaned name=shared_vfunc_498970 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdatePair360(PanelInterface* self, int x, int y)
{
    auto* pair = reinterpret_cast<int*>(reinterpret_cast<u8*>(self) + 0x360);
    if (pair[0] != x || pair[1] != y)
    {
        pair[0] = x;
        pair[1] = y;
        using InvalidateLayout = void (*)(PanelInterface*, bool, bool);
        reinterpret_cast<InvalidateLayout>(self->methods[0x240 / 8])(self, false, false);
    }
}

// @decomp va=0x1404a7e50 symbol=Panel_SetFlag39D status=cleaned name=shared_vfunc_4a7e50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetFlag39D(u8* self, u8 flag)
{
    u8& flags = self[0x39d];
    flags &= 0xfe;
    flags |= flag;
}

// @decomp va=0x140501ed0 symbol=Panel_SetFlag38 status=cleaned name=vgui::BaseTooltip::vfunc_4 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetFlag38(u8* self)
{
    u8& flags = self[0x38];
    flags &= 0xfe;
    flags |= 4;
}

// @decomp va=0x1405093f0 symbol=Panel_SetFlag27C status=cleaned name=CVGuiTree::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetFlag27C(u8* self, u8 flag)
{
    u8& flags = self[0x27c];
    flags &= 0xfe;
    flags |= flag;
}

// @decomp va=0x140504860 symbol=TreeNode_Forward8F0 status=cleaned name=vgui::TreeNodeDropPanel::vfunc_167 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward8F0(u8* self, void* event)
{
    auto* tree = *reinterpret_cast<PanelInterface**>(self + 0x280);
    int id = *reinterpret_cast<int*>(self + 0x27c);
    using Dispatch = void (*)(PanelInterface*, int, bool, void*);
    reinterpret_cast<Dispatch>(tree->methods[0x8f0 / 8])(tree, id, true, event);
}

// @decomp va=0x140504890 symbol=TreeNode_Forward8F8 status=cleaned name=vgui::TreeNodeDropPanel::vfunc_170 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward8F8(u8* self, void* event)
{
    auto* tree = *reinterpret_cast<PanelInterface**>(self + 0x280);
    int id = *reinterpret_cast<int*>(self + 0x27c);
    using Dispatch = void (*)(PanelInterface*, int, bool, void*);
    reinterpret_cast<Dispatch>(tree->methods[0x8f8 / 8])(tree, id, true, event);
}

// @decomp va=0x140505040 symbol=TreeNode_Forward900 status=cleaned name=vgui::TreeNode::vfunc_161 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeNode_Forward900(u8* self, void* source, void* event)
{
    auto* tree = *reinterpret_cast<PanelInterface**>(self + 0x2e0);
    int id = *reinterpret_cast<int*>(self + 0x27c);
    using Dispatch = void (*)(PanelInterface*, int, void*, void*);
    reinterpret_cast<Dispatch>(tree->methods[0x900 / 8])(tree, id, source, event);
}
