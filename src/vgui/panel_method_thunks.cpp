// VGUI panel virtual method thunks and forwarding wrappers
#include "tier0/platform.h"

namespace vgui { struct TextEntry3; }

extern "C" void Sub_140499CE0(void* self, int code); // 0x140499ce0
extern "C" void Sub_14049AE00(void* self, bool enabled); // 0x14049ae00
extern "C" void Sub_1404C3F70(void* self, bool enabled); // 0x1404c3f70
extern "C" void Sub_1404C6A70(void* self); // 0x1404c6a70
extern "C" void Sub_1404C72B0(void* self, int code); // 0x1404c72b0
extern "C" void Sub_1404C91E0(void* self); // 0x1404c91e0
extern "C" void Sub_1404D3460(void* self); // 0x1404d3460
extern "C" void Sub_1404D34D0(void* self); // 0x1404d34d0
extern "C" void Sub_1404D9330(void* self, bool selected); // 0x1404d9330
extern "C" void Sub_1404DB340(void* self, int index, int* x, int* y); // 0x1404db340
extern "C" void Sub_1404DBDC0(void* self); // 0x1404dbdc0
extern "C" void Sub_1404DC760(void* self, void* first, void* second); // 0x1404dc760
extern "C" void Sub_1404DDB50(void* self); // 0x1404ddb50
extern "C" void Sub_1404E5DD0(void* self); // 0x1404e5dd0
extern "C" void Sub_1404EB0A0(void* self, void* item); // 0x1404eb0a0
extern "C" void TextEntry_SelectNone(vgui::TextEntry3* self); // 0x1404fc730
extern "C" void* Sub_140489E10(); // 0x140489e10
extern "C" void* Sub_1404CDEF0(void* self, void* panel); // 0x1404cdef0

// @decomp va=0x1404980d0 symbol=Method_Forward_1404980D0 status=cleaned name=shared_vfunc_4980d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Method_Forward_1404980D0(void* self)
{
    Sub_1404D3460(self);
}

// @decomp va=0x1404980e0 symbol=Method_Forward_1404980E0 status=cleaned name=shared_vfunc_4980e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Method_Forward_1404980E0(void* self)
{
    Sub_1404D34D0(self);
}

// @decomp va=0x14049c2a0 symbol=CBuildModeNavCombo_SelectNone_14049C2A0 status=cleaned name=CBuildModeNavCombo::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CBuildModeNavCombo_SelectNone_14049C2A0(vgui::TextEntry3* self)
{
    TextEntry_SelectNone(self);
}

// @decomp va=0x14049df80 symbol=CvarToggleCheckButton_Forward_14049DF80 status=cleaned name=CvarToggleCheckButton::vfunc_286 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CvarToggleCheckButton_Forward_14049DF80(void* self, bool enabled)
{
    Sub_14049AE00(self, enabled);
}

// @decomp va=0x1404a8680 symbol=vgui_Forward_1404A8680 status=cleaned name=vgui::GraphPanel::vfunc_139 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404A8680(void* self)
{
    Sub_1404C91E0(self);
}

// @decomp va=0x1404ab9e0 symbol=Method_Forward_1404AB9E0 status=cleaned name=shared_vfunc_4ab9e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Method_Forward_1404AB9E0(void* self, bool enabled)
{
    Sub_1404C3F70(self, enabled);
}

// @decomp va=0x1404cde70 symbol=Method_Forward_1404CDE70 status=cleaned name=VGui::ForwardPanelOffset_0x130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Method_Forward_1404CDE70(void* self, void* panel)
{
    return Sub_1404CDEF0(static_cast<byte*>(self) + 0x130, panel);
}

// @decomp va=0x1404d3210 symbol=Method_Forward_1404D3210 status=cleaned name=VGui::ForwardPanelOffset_0x50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Method_Forward_1404D3210(void* self, void* panel)
{
    return Sub_1404CDEF0(static_cast<byte*>(self) + 0x50, panel);
}

// @decomp va=0x1404d9980 symbol=vgui_Select_1404D9980 status=cleaned name=vgui::RadioButton::vfunc_295 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Select_1404D9980(void* self)
{
    Sub_1404D9330(self, true);
}

// @decomp va=0x1404dfae0 symbol=vgui_Forward_1404DFAE0 status=cleaned name=vgui::RichText::vfunc_135 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404DFAE0(void* self)
{
    Sub_1404DBDC0(self);
}

// @decomp va=0x1404dfb40 symbol=vgui_Forward_1404DFB40 status=cleaned name=vgui::RichText::vfunc_107 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404DFB40(void* self)
{
    Sub_1404DDB50(self);
}

// @decomp va=0x1404dfbc0 symbol=vgui_Forward_1404DFBC0 status=cleaned name=vgui::RichText::vfunc_288 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404DFBC0(void* self, int index, int* x, int* y)
{
    Sub_1404DB340(self, index, x, y);
}

// @decomp va=0x1404dfbe0 symbol=vgui_Forward_1404DFBE0 status=cleaned name=vgui::RichText::vfunc_290 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404DFBE0(void* self, void* first, void* second)
{
    Sub_1404DC760(self, first, second);
}

// @decomp va=0x1404e5f10 symbol=vgui_Forward_1404E5F10 status=cleaned name=vgui::ScrollBarSlider::vfunc_111 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404E5F10(void* self)
{
    Sub_1404E5DD0(self);
}

// @decomp va=0x1404ea920 symbol=vgui_Forward_1404EA920 status=cleaned name=vgui::SectionedListPanel::vfunc_268 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Forward_1404EA920(void* self)
{
    Sub_1404EB0A0(self, nullptr);
}

// @decomp va=0x14074cad0 symbol=Method_Forward_14074CAD0 status=cleaned name=sub_14074cad0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_Forward_14074CAD0()
{
    return Sub_140489E10();
}

// @decomp va=0x14091d540 symbol=C_HL2RootPanel_Forward_14091D540 status=cleaned name=C_HL2RootPanel::vfunc_106 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_HL2RootPanel_Forward_14091D540(void* self)
{
    Sub_1404C6A70(self);
}

// @decomp va=0x14092c530 symbol=BaseModUI_Forward_14092C530 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModUI_Forward_14092C530(void* self, int code)
{
    Sub_1404C72B0(self, code);
}

// @decomp va=0x14092f130 symbol=GridButton_Forward_14092F130 status=cleaned name=GridButton::vfunc_111 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_Forward_14092F130(void* self, int code)
{
    Sub_140499CE0(self, code);
}
