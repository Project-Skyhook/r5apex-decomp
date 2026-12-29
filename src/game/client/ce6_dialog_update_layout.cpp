#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateDialogLayout.
// ---------------------------------------------------------------------------

namespace {
struct Frame;
struct Localize;
struct Surface;
struct PanelSurface;
struct Registry;
struct Footer;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
};
struct SurfaceMethods {
    void* pad00[0x1a8 / 8];
    void (*GetScreenSize)(Surface*, int*, int*);
    void* pad1b0[(0x2e8 - 0x1b0) / 8];
    void (*GetTextSize)(Surface*, int, const wchar_t*, int*, int*);
};
struct LocalizeMethods {
    void* pad00[0x58 / 8];
    const wchar_t* (*Find)(Localize*, const char*);
};
struct GeometryMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
    void* pad68[(0x270 - 0x68) / 8];
    Footer* (*Resolve)(PanelSurface*, void*, const char*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct Localize { LocalizeMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelSurface { GeometryMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Frame {
    FrameMethods* methods;
    byte pad008[0x41c - 8];
    int footerMode;
    byte pad420[0x458 - 0x420];
    int style;
    int titleFont;
    wchar_t title[256];
    int titleWidth;
    int titleHeight;
    int titleX;
    byte pad66c[0x678 - 0x66c];
    int tileWidth;
    int tileHeight;
    int height;
    int width;
    int tileColumns;
    int tileRows;
    int minimumColumns;
    int pinBottom;
    int pinLeft;
    int footerY;
    byte pad6a0[0x6c8 - 0x6a0];
    bool childrenPositioned;
    byte pad6c9[3];
    int buttonFont;
    bool showXboxIcon;
};
struct GameUI {
    byte pad000[0x328];
    int64 footer;
};
struct FooterPosition {
    byte pad00[0x3c];
    int x;
    int y;
    byte pad44[0xd8 - 0x44];
};
struct Footer {
    byte pad000[0x7a8];
    FooterPosition positions[3];
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Localize* g_Localize_14D40B388;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void Panel_SetBounds_1404C3930(Frame*, int, int, int, int);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);

static FORCEINLINE Footer* GetFooter(GameUI* ui) {
    if (!ui || ui->footer == -1)
        return nullptr;
    void* found = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, ui->footer);
    if (!found)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->Resolve(g_PanelSurface_14D40B358, found, g_ClientModule_167F4FAF0);
}
}

// @decomp va=0x140929960 symbol=UpdateDialogLayout_140929960 status=cleaned name=UpdateDialogLayout subsys=client_entities
extern "C" void UpdateDialogLayout_140929960(Frame* frame) {
    frame->childrenPositioned = false;
    Surface* drawSurface = g_Surface_14D40B3B0;
    const int font = frame->titleFont;
    int* measuredWidth = &frame->titleWidth;
    int* measuredHeight = &frame->titleHeight;
    SurfaceMethods* drawMethods = drawSurface->methods;
    drawMethods->GetTextSize(drawSurface, font, frame->title, measuredWidth, measuredHeight);
    const int minimum = frame->minimumColumns * frame->tileWidth;
    int& titleWidth = *measuredWidth;
    titleWidth = titleWidth > minimum ? titleWidth : minimum;
    if (titleWidth && frame->title[0]) {
        titleWidth += frame->titleX * 2;
    }
    if (frame->showXboxIcon) {
        const wchar_t* icon = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, "#GameUI_Icons_XboxButton");
        if (icon) {
            int iconWidth, iconHeight;
            g_Surface_14D40B3B0->methods->GetTextSize(g_Surface_14D40B3B0, frame->buttonFont, icon, &iconWidth, &iconHeight);
            titleWidth += frame->titleX + iconWidth;
        }
    }
    int screenWidth, screenHeight;
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int x, y;
    PanelSurface* surface = g_PanelSurface_14D40B358;
    GeometryMethods* methods = surface->methods;
    methods->GetPosition(surface, frame->methods->GetVPanel(frame), &x, &y);
    int width, height;
    surface = g_PanelSurface_14D40B358;
    methods = surface->methods;
    methods->GetSize(surface, frame->methods->GetVPanel(frame), &width, &height);

    const int title = titleWidth;
    const int tileWidth = frame->tileWidth;
    const int baseWidth = frame->tileColumns * tileWidth;
    const int tileHeight = frame->tileHeight;
    const int baseHeight = frame->tileRows * tileHeight;
    int panelWidth = title - (title % tileWidth);
    frame->width = baseWidth;
    frame->height = baseHeight;
    if (panelWidth && panelWidth < title)
        panelWidth += tileWidth;
    if (panelWidth < baseWidth) {
        panelWidth = baseWidth;
    } else if (frame->style != 4) {
        panelWidth += tileWidth;
    }
    const int panelHeight = title ? baseHeight + tileHeight : baseHeight;
    x = frame->pinLeft;
    y = screenHeight - frame->pinBottom - panelHeight;
    Panel_SetBounds_1404C3930(frame, x, y, panelWidth, panelHeight);
    if (Footer* footer = GetFooter(g_pGameUI_14D4DCFE8)) {
        const int footerY = frame->footerY + panelHeight + y;
        const int mode = frame->footerMode;
        int index;
        if (mode == 4)
            index = mode - 3;
        else
            index = mode == 3 ? 2 : 0;
        footer->positions[index].x = x;
        footer->positions[index].y = footerY;
        FooterPanel_UpdateLayout_14093E940(footer);
    }
}
