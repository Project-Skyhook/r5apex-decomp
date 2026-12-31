#include "tier0/platform.h"

namespace
{
struct PanelVtbl
{
    u8 pad_00[0xA8];
    void (*AddChild)(void* self, void* child, int flags);
    u8 pad_B0[0xF8];
    void (*GetScreenSize)(void* self, int* w, int* h);
};

struct PanelSys
{
    PanelVtbl* vtbl;
};

struct SDKRootPanel
{
    void* vtbl;              // +0x00
    u8 pad_08[0x60];
    void* m_vpanel68;        // +0x68
    u8 pad_70[0x28];
    u32 m_flags98;           // +0x98
    u8 pad_9C[0x1DC];
    u64 m_q278;              // +0x278
    u64 m_q280;              // +0x280
    u64 m_q288;              // +0x288
    u32 m_d290;              // +0x290
};

extern "C" void ConstructPanel_1404C1920(void* self, void* parent, const char* name);
extern "C" void SetParent_1404C49B0(void* self, void* vpanel);
extern "C" void W8_Panel_SetBounds(void* self, int x, int y, int w, int h);
extern "C" PanelSys* g_pSurface_14d40b3b0;
extern "C" PanelSys* g_pVGui_14d40b3c0;
extern "C" void* vtbl_14147b718;
}

// @decomp va=0x14091d370 symbol=SDKRootPanel_Ctor_14091D370 status=cleaned name=SDKRootPanel_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE SDKRootPanel* SDKRootPanel_Ctor_14091D370(SDKRootPanel* self, void* vpanel, int h)
{
    ConstructPanel_1404C1920(self, nullptr, "SDK Root Panel");
    self->vtbl = &vtbl_14147b718;
    self->m_q278 = 0;
    self->m_q280 = 0;
    self->m_q288 = 0;
    self->m_d290 = 0;
    SetParent_1404C49B0(self, vpanel);
    self->m_flags98 &= ~0x1Cu;
    int w1;
    auto* surface = g_pSurface_14d40b3b0;
    self->m_flags98 |= 0x20u;
    surface->vtbl->GetScreenSize(surface, &w1, &h);
    const int firstHeight = h;
    int w2, h2;
    g_pSurface_14d40b3b0->vtbl->GetScreenSize(g_pSurface_14d40b3b0, &w2, &h2);
    W8_Panel_SetBounds(self, 0, 0, w2, firstHeight);
    g_pVGui_14d40b3c0->vtbl->AddChild(g_pVGui_14d40b3c0, self->m_vpanel68, 0);
    return self;
}
