#include "tier0/platform.h"

namespace
{
// Forward the three integer argument registers unchanged. The concrete
// method signatures depend on the interface implementation.
struct VirtualObject
{
    using Method = u64 (*)(VirtualObject*, u64, u64, u64);
    const Method* methods;
};
}

// @decomp va=0x14048da30 symbol=vgui__BuildGroup_Forward_14048DA30 status=cleaned name=vgui::BuildGroup::vfunc_20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__BuildGroup_Forward_14048DA30(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[12](self, param1, param2, param3);
}

// @decomp va=0x14049f5b0 symbol=Interface_Forward_14049F5B0 status=cleaned name=shared_vfunc_49f5b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Interface_Forward_14049F5B0(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[241](self, param1, param2, param3);
}

// @decomp va=0x1404a7570 symbol=Interface_Forward_1404A7570 status=cleaned name=shared_vfunc_4a7570 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1404A7570(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[263](self, param1, param2, param3);
}

// @decomp va=0x1404b1990 symbol=vgui__ListPanel_Forward_1404B1990 status=cleaned name=vgui::ListPanel::vfunc_271 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__ListPanel_Forward_1404B1990(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[270](self, param1, param2, param3);
}

// @decomp va=0x1404c9540 symbol=Interface_Forward_1404C9540 status=cleaned name=shared_vfunc_4c9540 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1404C9540(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[5](self, param1, param2, param3);
}

// @decomp va=0x1404defd0 symbol=vgui__RichTextCommon_Forward_1404DEFD0 status=cleaned name=vgui::RichTextCommon::vfunc_280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__RichTextCommon_Forward_1404DEFD0(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[239](self, param1, param2, param3);
}

// @decomp va=0x1404e4810 symbol=vgui__ScrollBar_Forward_1404E4810 status=cleaned name=vgui::ScrollBar::vfunc_258 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__ScrollBar_Forward_1404E4810(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[256](self, param1, param2, param3);
}

// @decomp va=0x1404e6170 symbol=vgui__SectionedListPanel_Forward_1404E6170 status=cleaned name=vgui::SectionedListPanel::vfunc_251 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__SectionedListPanel_Forward_1404E6170(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[252](self, param1, param2, param3);
}

// @decomp va=0x1404ede00 symbol=Interface_Forward_1404EDE00 status=cleaned name=shared_vfunc_4ede00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1404EDE00(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[110](self, param1, param2, param3);
}

// @decomp va=0x1405130c0 symbol=CWin32Surface_Forward_1405130C0 status=cleaned name=CWin32Surface::vfunc_141 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 CWin32Surface_Forward_1405130C0(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[113](self, param1, param2, param3);
}

// @decomp va=0x140515100 symbol=CWin32Surface_Forward_140515100 status=cleaned name=CWin32Surface::vfunc_54 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 CWin32Surface_Forward_140515100(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[53](self, param1, param2, param3);
}

// @decomp va=0x1409253a0 symbol=vgui__URLButton_Forward_1409253A0 status=cleaned name=vgui::URLButton::vfunc_291 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__URLButton_Forward_1409253A0(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[290](self, param1, param2, param3);
}

// @decomp va=0x1409397f0 symbol=vgui__RuiScrollBar_Forward_1409397F0 status=cleaned name=vgui::RuiScrollBar::vfunc_252 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_1409397F0(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[250](self, param1, param2, param3);
}

// @decomp va=0x140939800 symbol=vgui__RuiScrollBar_Forward_140939800 status=cleaned name=vgui::RuiScrollBar::vfunc_253 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939800(VirtualObject* self, u64 param1, u64 param2, u64 param3)
{
    return self->methods[251](self, param1, param2, param3);
}

// @decomp va=0x140505680 symbol=vgui__TreeNode_Forward_140505680 status=cleaned name=vgui::TreeNode::vfunc_15 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui__TreeNode_Forward_140505680(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x2c0);
    return self->methods[15](self, param1, param2, param3);
}

// @decomp va=0x140939770 symbol=vgui__RuiScrollBar_Forward_140939770 status=cleaned name=vgui::RuiScrollBar::vfunc_239 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939770(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[239](self, param1, param2, param3);
}

// @decomp va=0x140939790 symbol=vgui__RuiScrollBar_Forward_140939790 status=cleaned name=vgui::RuiScrollBar::vfunc_240 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939790(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[240](self, param1, param2, param3);
}

// @decomp va=0x1409397b0 symbol=vgui__RuiScrollBar_Forward_1409397B0 status=cleaned name=vgui::RuiScrollBar::vfunc_241 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_1409397B0(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[242](self, param1, param2, param3);
}

// @decomp va=0x1409397d0 symbol=vgui__RuiScrollBar_Forward_1409397D0 status=cleaned name=vgui::RuiScrollBar::vfunc_242 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_1409397D0(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[243](self, param1, param2, param3);
}

// @decomp va=0x140939810 symbol=vgui__RuiScrollBar_Forward_140939810 status=cleaned name=vgui::RuiScrollBar::vfunc_245 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939810(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[241](self, param1, param2, param3);
}

// @decomp va=0x140939830 symbol=vgui__RuiScrollBar_Forward_140939830 status=cleaned name=vgui::RuiScrollBar::vfunc_246 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939830(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[248](self, param1, param2, param3);
}

// @decomp va=0x140939900 symbol=vgui__RuiScrollBar_Forward_140939900 status=cleaned name=vgui::RuiScrollBar::vfunc_243 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939900(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[244](self, param1, param2, param3);
}

// @decomp va=0x140939920 symbol=vgui__RuiScrollBar_Forward_140939920 status=cleaned name=vgui::RuiScrollBar::vfunc_244 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 vgui__RuiScrollBar_Forward_140939920(u8* owner, u64 param1, u64 param2, u64 param3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x280);
    return self->methods[245](self, param1, param2, param3);
}
