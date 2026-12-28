#include "tier0/platform.h"

extern "C" int Sub_1404DB470(void* self, int x, int y); // 0x1404db470
extern "C" void Sub_1409301A0(void* self); // 0x1409301a0
extern "C" wchar_t* Sub_1404DB030(void* self, const char* text, wchar_t* output, u64 capacity); // 0x1404db030

// @decomp va=0x1404dfb80 symbol=vgui_Forward_1404DFB80 status=cleaned name=vgui::RichText::vfunc_283 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE wchar_t* vgui_Forward_1404DFB80(void* self, const char* text, wchar_t* output, u64 capacity)
{
    return Sub_1404DB030(self, text, output, capacity);
}

// @decomp va=0x1404dfbd0 symbol=vgui_Forward_1404DFBD0 status=cleaned name=vgui::RichText::vfunc_289 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int vgui_Forward_1404DFBD0(void* self, int x, int y)
{
    return Sub_1404DB470(self, x, y);
}

// @decomp va=0x14092f7d0 symbol=GridButtonListPanel_Forward_14092F7D0 status=cleaned name=GridButtonListPanel::vfunc_266 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_Forward_14092F7D0(void* self)
{
    Sub_1409301A0(self);
}
