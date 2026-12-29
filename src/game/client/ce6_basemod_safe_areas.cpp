#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::CBaseModFrame::vfunc_138 (BaseModFrame_PaintSafeAreas).
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct PanelSurface;
struct DrawSurface;
struct PanelMethods { void* (*GetVPanel)(Panel*); };
struct Panel { PanelMethods* methods; };
struct SurfaceMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
};
struct PanelSurface { SurfaceMethods* methods; };
struct DrawMethods {
    void* pad000[0x70 / 8];
    void (*SetColor)(DrawSurface*, int, int, int, int);
    void* pad078[(0x98 - 0x78) / 8];
    void (*Outline)(DrawSurface*, int, int, int, int);
    void* pad0a0[(0x1a8 - 0xa0) / 8];
    void (*GetScreenSize)(DrawSurface*, int*, int*);
};
struct DrawSurface { DrawMethods* methods; };
extern "C" bool g_DrawSafeAreas_14D4DCFCD;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" DrawSurface* g_DrawSurface_14D40B3B0;

static FORCEINLINE void DrawSafeArea(float ratio, int green, int& screenWidth, int& screenHeight,
                                     int& x, int& y, int& width, int& height) {
    const int windowWidth = screenWidth;
    const int windowHeight = screenHeight;
    const int panelX = x;
    const int panelY = y;
    const int left = static_cast<int>(static_cast<float>(windowWidth) * ratio);
    const int top = static_cast<int>(static_cast<float>(windowHeight) * ratio);
    if (left >= panelX && top >= panelY && windowWidth - left <= width - panelX
        && windowHeight - top <= height - panelY) {
        g_DrawSurface_14D40B3B0->methods->SetColor(g_DrawSurface_14D40B3B0, 255, green, 0, 255);
        DrawSurface* surface = g_DrawSurface_14D40B3B0;
        surface->methods->Outline(surface, left - x, top - y, screenWidth - left - x, screenHeight - top - y);
    }
}
}

// @decomp va=0x140928660 symbol=BaseModFrame_PaintSafeAreas status=cleaned name=BaseModUI::CBaseModFrame::vfunc_138 subsys=client_entities
extern "C" void BaseModFrame_PaintSafeAreas(Panel* panel) {
    if (!g_DrawSafeAreas_14D4DCFCD)
        return;
    int screenWidth, screenHeight;
    g_DrawSurface_14D40B3B0->methods->GetScreenSize(g_DrawSurface_14D40B3B0, &screenWidth, &screenHeight);
    int x, y;
    {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->GetPosition(surface, panel->methods->GetVPanel(panel), &x, &y);
    }
    int width, height;
    {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->GetSize(surface, panel->methods->GetVPanel(panel), &width, &height);
    }
    DrawSafeArea(0.05f, 0, screenWidth, screenHeight, x, y, width, height);
    DrawSafeArea(0.075f, 255, screenWidth, screenHeight, x, y, width, height);
}
