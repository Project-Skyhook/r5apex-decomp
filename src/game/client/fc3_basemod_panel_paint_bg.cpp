// BaseModUI main panel: paints backdrop dim/blackout overlay when active.
#include "tier0/platform.h"

namespace
{
struct ClientMode
{
    struct VTable
    {
        void* pad0[0x690 / 8];
        const char* (*GetLevelName)(ClientMode*);
        void* pad1[(0x818 - 0x698) / 8];
        bool (*IsInGame)(ClientMode*);
        void* pad2[(0x980 - 0x820) / 8];
        bool (*IsBlackout)(ClientMode*);
    }* vtable;
};

struct VGuiPanel
{
    struct VTable
    {
        void* pad[0x60 / 8];
        void (*GetSize)(VGuiPanel*, uintptr_t vpanel, int& w, int& h);
    }* vtable;
};

struct Color
{
    byte r, g, b, a;
    FORCEINLINE Color(byte r_, byte g_, byte b_, byte a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad0[0x68 / 8];
        void (*DrawSetColorPacked)(VGuiSurface*, Color color);
        void (*DrawSetColor)(VGuiSurface*, int r, int g, int b, int a);
        void* pad1[(0x80 - 0x78) / 8];
        void (*DrawFilledRect)(VGuiSurface*, int x0, int y0, int x1, int y1);
        void* pad2[(0x158 - 0x88) / 8];
        void (*DrawSetTexture)(VGuiSurface*, int id);
        void* pad3[(0x168 - 0x160) / 8];
        void (*DrawTexturedRect)(VGuiSurface*, int x0, int y0, int x1, int y1);
    }* vtable;
};

struct BaseModPanel
{
    struct VTable
    {
        uintptr_t (*GetVPanel)(BaseModPanel*);
    }* vtable;
    byte pad_08[0x2d4];
    u16 m_nSlot;          // +0x2dc
    byte pad_2de[0x82];
    byte m_bHasBlur;      // +0x360
    byte pad_361[7];
    int m_nBgTexture;     // +0x368
    byte pad_36c[0xc];
    byte m_bSkipPaint;    // +0x378
};

extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" VGuiPanel* g_pVGuiPanel_14D40B358;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B3B0;

extern "C" bool Panel_ShouldShowBg_14092B610(BaseModPanel* self);
extern "C" bool Panel_DrawBgLayer_14092CEA0(BaseModPanel* self, u16 slot);
extern "C" void Panel_RefreshBg_14092CBF0(BaseModPanel* self);
extern "C" bool Hud_IsOverlayActive_140752AB0();
}

// @decomp va=0x14092d220 symbol=CBaseModPanel_PaintBackground_14092D220 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_134 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseModPanel_PaintBackground_14092D220(BaseModPanel* self)
{
    if (self->m_bSkipPaint)
        return;

    const char* level = g_pClientMode_14D415040->vtable->GetLevelName(g_pClientMode_14D415040);
    if (level && level[0] && !g_pClientMode_14D415040->vtable->IsInGame(g_pClientMode_14D415040))
        return;

    const char* level2 = g_pClientMode_14D415040->vtable->GetLevelName(g_pClientMode_14D415040);
    if (level2 && level2[0] && g_pClientMode_14D415040->vtable->IsInGame(g_pClientMode_14D415040))
        return;

    int w, h;
    VGuiPanel* vguiPanel = g_pVGuiPanel_14D40B358;
    vguiPanel->vtable->GetSize(vguiPanel, self->vtable->GetVPanel(self), w, h);

    if (g_pClientMode_14D415040->vtable->IsBlackout(g_pClientMode_14D415040))
    {
        g_pVGuiSurface_14D40B3B0->vtable->DrawSetColorPacked(g_pVGuiSurface_14D40B3B0, Color(0, 0, 0, 255));
        g_pVGuiSurface_14D40B3B0->vtable->DrawFilledRect(g_pVGuiSurface_14D40B3B0, 0, 0, w, h);
        return;
    }

    if (self->m_bHasBlur && Panel_ShouldShowBg_14092B610(self))
    {
        if (Panel_DrawBgLayer_14092CEA0(self, self->m_nSlot))
            return;
        Panel_RefreshBg_14092CBF0(self);
    }

    if (Hud_IsOverlayActive_140752AB0())
        return;

    g_pVGuiSurface_14D40B3B0->vtable->DrawSetColor(g_pVGuiSurface_14D40B3B0, 64, 64, 30, 255);
    g_pVGuiSurface_14D40B3B0->vtable->DrawSetTexture(g_pVGuiSurface_14D40B3B0, self->m_nBgTexture);
    g_pVGuiSurface_14D40B3B0->vtable->DrawTexturedRect(g_pVGuiSurface_14D40B3B0, 0, 0, w, h);
}
