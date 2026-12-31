#include "tier0/platform.h"

namespace URLButtonMouseImpl
{
struct IInputVtbl
{
    u8 m_pad00[0x10];
    void (*SetMouseCapture)(void* self, u64 vpanel);
    u8 m_pad18[0x18];
    u64 (*GetMouseOver)(void* self);
};

struct IInput
{
    IInputVtbl* vtbl;
};

struct URLButtonVtbl
{
    u64 (*GetVPanel)(void* self);
    u8 m_pad08[0x20];
    void (*Repaint)(void* self);
    u8 m_pad30[0x48];
    void (*RequestFocus)(void* self, s32 prev);
    u8 m_pad80[0x178];
    bool (*IsEnabled)(void* self);
    u8 m_pad200[0x288];
    bool (*IsFocusable)(void* self);
    u8 m_pad490[0x460];
    void (*SetDepressed)(void* self, bool depressed);
    bool (*IsDepressed)(void* self);
    u8 m_pad900[0x08];
    bool (*IsDrawingFocusBox)(void* self);
    void (*DoClick)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E (bit 5 = 0x20)
    u8 m_pad320[0x10];
    s32 m_nMode;  // +0x330
};

extern "C" IInput* g_Input_14D40B3B8;
} // namespace URLButtonMouseImpl

using namespace URLButtonMouseImpl;
extern "C" void* g_Surface_14D40B3B0;

// @decomp va=0x140926740 symbol=ReleasePanelCapture_140926740 status=cleaned name=ReleasePanelCapture subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleasePanelCapture_140926740(u8* self, int cursor)
{
    self[0x3a8] = 0;
    using SetCapture = void (*)(void*, void*);
    using Notify = void (*)(void*);
    using SetInt = void (*)(void*, int);
    using Handle = void* (*)(void*);
    using SetPos = void (*)(void*, int, int);
    void* input = g_Input_14D40B3B8;
    (*reinterpret_cast<SetCapture**>(input))[2](input, nullptr);
    (*reinterpret_cast<Notify**>(self))[0x8c8 / 8](self);
    (*reinterpret_cast<SetInt**>(self))[0x78 / 8](self, 0);
    input = g_Input_14D40B3B8;
    auto* methods = *reinterpret_cast<SetCapture**>(input);
    void* handle = (*reinterpret_cast<Handle**>(self))[0](self);
    methods[1](input, handle);
    if (cursor)
    {
        void* panel = *reinterpret_cast<void**>(self + 0x3b8);
        (*reinterpret_cast<SetInt**>(panel))[0x220 / 8](panel, cursor);
        void* surface = g_Surface_14D40B3B0;
        (*reinterpret_cast<SetInt**>(surface))[0x218 / 8](surface, cursor);
        if (cursor != 1)
        {
            input = g_Input_14D40B3B8;
            int* position = reinterpret_cast<int*>(self + 0x3c0);
            (*reinterpret_cast<SetPos**>(input))[7](input, position[0], position[1]);
        }
    }
}

// @decomp va=0x1409261c0 symbol=BeginPanelPress_1409261C0 status=cleaned name=BeginPanelPress subsys=client_entities
extern "C" DECOMP_NOINLINE void BeginPanelPress_1409261C0(URLButton* self)
{
    if (!self->vtbl->IsEnabled(self))
        return;
    if (self->m_nMode == 1)
    {
        if (self->vtbl->IsFocusable(self))
            self->vtbl->RequestFocus(self, 0);
        self->vtbl->DoClick(self);
    }
    else if (self->vtbl->IsDrawingFocusBox(self) && !self->m_nMode)
    {
        if (self->vtbl->IsFocusable(self))
            self->vtbl->RequestFocus(self, 0);
        self->vtbl->SetDepressed(self, true);
        self->vtbl->Repaint(self);
        auto* input = g_Input_14D40B3B8;
        auto* methods = input->vtbl;
        u64 handle = self->vtbl->GetVPanel(self);
        methods->SetMouseCapture(input, handle);
    }
}

// @decomp va=0x140926290 symbol=URLButton_OnMouseReleased_140926290 status=cleaned name=vgui::URLButton::OnMouseReleased subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_OnMouseReleased_140926290(URLButton* self)
{
    if (self->vtbl->IsDrawingFocusBox(self))
        g_Input_14D40B3B8->vtbl->SetMouseCapture(g_Input_14D40B3B8, 0);

    if (self->m_nMode == 1)
        return;

    if (!self->vtbl->IsDepressed(self) && self->m_nMode == 0)
        return;

    if (self->vtbl->IsEnabled(self))
    {
        u64 mouseOver = g_Input_14D40B3B8->vtbl->GetMouseOver(g_Input_14D40B3B8);
        if (self->vtbl->GetVPanel(self) == mouseOver || (static_cast<u8>((self->m_nFlags >> 5)) & 1))
        {
            self->vtbl->DoClick(self);
            self->vtbl->Repaint(self);
            return;
        }
    }

    self->vtbl->SetDepressed(self, false);
    self->vtbl->Repaint(self);
}
