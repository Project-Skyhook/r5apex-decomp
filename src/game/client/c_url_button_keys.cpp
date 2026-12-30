// vgui::URLButton::OnKeyCodePressed implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace URLButton128Impl
{
struct IInputVtbl
{
    u8 m_pad00[0x10];
    void (*SetMouseCapture)(void* self, u64 vpanel);
};

struct IInput
{
    IInputVtbl* vtbl;
};

struct URLButtonVtbl
{
    u8 m_pad00[0x370];
    void (*OnKeyCodePressed)(void* self, s32 code);
    u8 m_pad378[0x550];
    void (*SetDepressed)(void* self, bool depressed);
    u8 m_pad8D0[0x38];
    bool (*IsDrawingFocusBox)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E (bit 5 = 0x20)
};

extern "C" IInput* g_pVGuiInput_14D40B3B8;
extern "C" void Label_OnKeyCodePressed_1404C72B0(URLButton* self, s32 code);
} // namespace URLButton128Impl

using namespace URLButton128Impl;

// @decomp va=0x140926360 symbol=URLButton_OnKeyCodePressed_140926360 status=cleaned name=vgui::URLButton::OnKeyCodePressed subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_OnKeyCodePressed_140926360(URLButton* self, s32 code)
{
    if (code == 0x40 || code == 0x41)
    {
        self->vtbl->SetDepressed(self, true);
        self->m_nFlags |= 0x20;
        _ReadWriteBarrier();
        u32 key;
        _addcarry_u32(0, 0x6C, 0, &key);
        _ReadWriteBarrier();
        self->vtbl->OnKeyCodePressed(self, key);
        if (self->vtbl->IsDrawingFocusBox(self))
            g_pVGuiInput_14D40B3B8->vtbl->SetMouseCapture(g_pVGuiInput_14D40B3B8, 0);
        return;
    }

    self->m_nFlags &= ~0x20;
    Label_OnKeyCodePressed_1404C72B0(self, code);
}
