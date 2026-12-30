// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct FocusPanel { void** vtbl; byte reserved[0x388]; void* m_pPrevFocus; };
struct FocusInput { void** vtbl; };
extern "C" FocusInput* g_Input_14D40B3B8;
}

// @decomp va=0x1404a4fb0 size=128 symbol=Panel_OnFocus_1404A4FB0 status=cleaned name=Panel::OnFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_OnFocus_1404A4FB0(FocusPanel* self)
{
    reinterpret_cast<void (*)(FocusPanel*)>(self->vtbl[0x878 / 8])(self);
    reinterpret_cast<void (*)(FocusPanel*, bool, bool)>(self->vtbl[0x240 / 8])(self, false, false);
    reinterpret_cast<void (*)(FocusPanel*)>(self->vtbl[0x850 / 8])(self);
    FocusInput* input = g_Input_14D40B3B8;
    self->m_pPrevFocus = reinterpret_cast<void* (*)(FocusInput*)>(input->vtbl[0xA8 / 8])(input);
    FocusInput* current = g_Input_14D40B3B8;
    void** methods = current->vtbl;
    void* vp = reinterpret_cast<void* (*)(FocusPanel*)>(self->vtbl[0])(self);
    reinterpret_cast<void (*)(FocusInput*, void*)>(methods[0xB0 / 8])(current, vp);
}
