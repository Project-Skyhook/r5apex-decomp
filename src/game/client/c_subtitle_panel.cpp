// Center the translucent background behind the active subtitle label.
#include "tier0/platform.h"

namespace
{
struct Color
{
    byte r, g, b, a;
    FORCEINLINE Color(byte r_, byte g_, byte b_, byte a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct VGuiPanel
{
    struct VTable
    {
        void* pad0[0x18 / 8];
        void (*GetPos)(VGuiPanel*, uintptr_t vpanel, int& x, int& y);
        void* pad1[(0x60 - 0x20) / 8];
        void (*GetSize)(VGuiPanel*, uintptr_t vpanel, int& w, int& h);
    }* vtable;
};

struct SubtitleLabel
{
    struct VTable
    {
        uintptr_t (*GetVPanel)(SubtitleLabel*);
        void* pad0[(0x788 - 0x08) / 8];
        void (*GetContentSize)(SubtitleLabel*, int& wide, int& tall);
    }* vtable;
};

struct CSubtitlePanel
{
    struct VTable
    {
        uintptr_t (*GetVPanel)(CSubtitlePanel*);
        void* pad0[(0x498 - 0x08) / 8];
        void (*DrawBox)(CSubtitlePanel*, int x, int y, int wide, int tall, Color color, float alpha, bool hollow, bool unknown);
    }* vtable;
    byte pad_08[0x400];
    SubtitleLabel* m_pLabel; // +0x408
    int m_nPadDefault;       // +0x410
    int m_nPadMode1;         // +0x414
    int m_nPadMode2;         // +0x418
};

struct DisplayMode
{
    byte pad_00[0x6c];
    int m_nMode; // +0x6c
};

extern "C" VGuiPanel* g_pVGuiPanel_14D40B358;
extern "C" DisplayMode* g_pDisplayMode_1422CA278;

static FORCEINLINE VGuiPanel* ipanel()
{
    return g_pVGuiPanel_14D40B358;
}
}

// @decomp va=0x140747130 symbol=CSubtitlePanel_PaintBackground_140747130 status=cleaned name=CSubtitlePanel::PaintBackground subsys=client_entities
extern "C" DECOMP_NOINLINE void CSubtitlePanel_PaintBackground_140747130(CSubtitlePanel* self)
{
    struct Layout
    {
        int labelY;
        int labelH;
        int selfW;
        int labelX;
        int panelH;
        int selfH;
    } layout;

    int contentW;
    int contentH;
    int labelW;
    self->m_pLabel->vtable->GetContentSize(self->m_pLabel, contentW, contentH);
    if (contentW == 0 || contentH == 0)
        return;

    SubtitleLabel* label = self->m_pLabel;
    ipanel()->vtable->GetPos(ipanel(), label->vtable->GetVPanel(label), layout.labelX, layout.labelY);

    ipanel()->vtable->GetSize(ipanel(), label->vtable->GetVPanel(label), labelW, layout.labelH);

    int boxW;
    {
        int panelW;
        ipanel()->vtable->GetSize(ipanel(), self->vtable->GetVPanel(self), panelW, layout.panelH);

        boxW = static_cast<int>(static_cast<float>(panelW) * 0.05f + static_cast<float>(labelW));
    }
    int extraH;
    switch (g_pDisplayMode_1422CA278->m_nMode)
    {
    case 1:
        extraH = self->m_nPadMode1;
        break;
    case 2:
        extraH = self->m_nPadMode2;
        break;
    default:
        extraH = self->m_nPadDefault;
        break;
    }

    int boxH = contentH + extraH;
    ipanel()->vtable->GetSize(ipanel(), self->vtable->GetVPanel(self), layout.selfW, layout.selfH);

    int x = (layout.selfW - boxW) / 2;
    int y = layout.labelH + layout.labelY - contentH / 2 - boxH / 2;
    self->vtable->DrawBox(self, x, y, boxW, boxH, Color(0, 0, 0, 150), 1.0f, false, false);
}
