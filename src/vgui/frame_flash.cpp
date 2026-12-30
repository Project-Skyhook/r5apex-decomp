// @decomp-ltcg
#include "panel_action_messages.h"

namespace
{
struct Frame
{
    void** methods;
    u8 reserved[0x394];
    u8 unused : 3;
    u8 flashing : 1;
    u8 active : 1;
};
extern "C" VirtualObj* g_Surface_14D40B3B0;
extern "C" float g_FlashDelay_1415BBA58;
}

// @decomp va=0x1404a7730 symbol=Frame_FlashWindow status=cleaned name=Frame_FlashWindow subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_FlashWindow(Frame* self)
{
    if (!self->flashing)
        return;
    self->active = 1;
    auto* surface = g_Surface_14D40B3B0;
    auto methods = surface->vtbl;
    auto panel = reinterpret_cast<void* (*)(Frame*)>(self->methods[0])(self);
    reinterpret_cast<void (*)(VirtualObj*, void*, bool)>(methods[0x1e8 / 8])(surface, panel, true);
    self->active = !self->active;
    auto message = new KeyValues("FlashWindow");
    reinterpret_cast<void (*)(Frame*, Frame*, KeyValues*, float)>(self->methods[0x158 / 8])(self, self, message, g_FlashDelay_1415BBA58);
}
