#include "tier0/memalloc.h"

namespace
{
struct Label;
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x2f0];
    Label* label;
};
struct Surface
{
    struct Methods
    {
        void* slots[62];
        void (*SetTitle)(Surface*, void*, const wchar_t*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Label* TextLabel_Init_1404FE4C0(void*, const char*);
extern "C" void TextLabel_SetText_1404FEF80(Label*, const wchar_t*, int, void*, u64);
}

// @decomp va=0x1404a5f70 symbol=Panel_SetTitle_1404A5F70 status=cleaned name=vgui::Frame::SetTitle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetTitle_1404A5F70(Panel* self, const wchar_t* text, bool updateTitle)
{
    if (!self->label)
    {
        auto p = MemAlloc_Get()->AllocImpl(0x3c0);
        self->label = p ? TextLabel_Init_1404FE4C0(p, "") : nullptr;
    }
    TextLabel_SetText_1404FEF80(self->label, text, 0, nullptr, 0);
    if (updateTitle)
    {
        auto surface = g_Surface_14D40B3B0;
        auto methods = surface->methods;
        methods->SetTitle(surface, self->methods->Handle(self), text);
    }
    self->methods->Repaint(self);
}
