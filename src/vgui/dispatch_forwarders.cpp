#include "tier0/platform.h"

struct PanelBase;
struct Panel;
struct RichText;

extern "C" void W8_Panel_SetBounds(PanelBase*, int, int, int, int);
extern "C" void Panel_PaintBackground_1404C4590(Panel*);
extern "C" void RichText_LayoutActiveControl(RichText*, int, int);

// @decomp va=0x1404a8030 symbol=Dispatch_1404A8030 status=cleaned name=VGui::DispatchSetBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Dispatch_1404A8030(PanelBase* self, int x, int y, int width, int height)
{
    W8_Panel_SetBounds(self, x, y, width, height);
}

// @decomp va=0x1404b3770 symbol=Dispatch_1404B3770 status=cleaned name=VGui::DispatchPaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Dispatch_1404B3770(Panel* self)
{
    Panel_PaintBackground_1404C4590(self);
}

// @decomp va=0x1404dfc20 symbol=Dispatch_1404DFC20 status=cleaned name=vgui::RichText::vfunc_294 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Dispatch_1404DFC20(RichText* self, int width, int y)
{
    RichText_LayoutActiveControl(self, width, y);
}

extern "C" u64 ForwardTo_14048ECF0(u64, u64, u64, u64);

// @decomp va=0x14049f220 symbol=ForwardArgs_49F220 status=cleaned name=VGui::ForwardMember0x280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 ForwardArgs_49F220(u64 a, u64 b, u64 c, u64 d)
{
    return ForwardTo_14048ECF0(*reinterpret_cast<u64*>(a + 0x280), b, c, d);
}
