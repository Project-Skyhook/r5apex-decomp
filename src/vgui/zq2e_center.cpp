// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad[0x240 - 8];
        void (*Update)(Panel*, bool, bool);
        byte more[0x788 - 0x248];
        void (*GetContentSize)(Panel*, int&, int&);
        byte gap[0x978 - 0x790];
        void (*GetClientArea)(Panel*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x3c8 - 8];
    Panel* label;
    byte gap[0x18];
    Panel* owner;
    byte flags;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
};
struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPos)(Input*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
extern "C" Input* Input_14D40B3B8;
extern "C" Surface* Surface_14D40B3B0;
extern "C" void Layout_1404A6860(Panel*);
extern "C" void SetPos_1404C37E0(Panel*, int, int);
}

// @decomp va=0x1404be270 symbol=PerformLayout_1404BE270 status=cleaned name=vgui::GuiMessageBox::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404BE270(Panel* self, int)
{
    Layout_1404A6860(self);
    int w, h;
    self->label->methods->GetContentSize(self->label, w, h);
    self->label->SetSize(w, h);
    w += 100;
    h += 100;
    self->SetSize(w, h);

    struct Metrics
    {
        int mouseX, panelH, mouseY, screenW, screenH;
    } m;

    if (self->flags & 2)
    {
        int pw;
        Input_14D40B3B8->methods->GetCursorPos(Input_14D40B3B8, m.mouseX, m.mouseY);
        self->methods->Update(self, true, false);
        self->GetSize(pw, m.panelH);
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, m.screenW, m.screenH);
        int x = m.mouseX - pw / 2;
        int y = m.mouseY - m.panelH / 2;
        if (x + pw > m.screenW) x = m.screenW - pw;
        if (y + _mm_cvtsi128_si32(_mm_cvtsi32_si128(m.panelH)) > m.screenH) y = m.screenH - m.panelH;
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        self->SetPos(x, y);
        return;
    }
    else if (self->owner)
    {
        int pw;
        self->owner->GetPos(m.mouseY, m.screenH);
        self->owner->GetSize(m.screenW, pw);
        self->SetPos(m.mouseY + (m.screenW - w) / 2, m.screenH + (pw - h) / 2);
        return;
    }
    else
    {
        int pw;
        Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, m.screenH, pw);
        SetPos_1404C37E0(self, (m.screenH - w) / 2, (pw - h) / 2);
    }
}
