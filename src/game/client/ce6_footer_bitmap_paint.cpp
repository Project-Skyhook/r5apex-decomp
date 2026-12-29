#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CFooterBitmapButton::vfunc_134 (FooterBitmapButton_Paint).
// ---------------------------------------------------------------------------

namespace {
struct Button;
struct Geometry;
struct Surface;
struct GeometryMethods {
    void* pad00[3];
    void (*GetPosition)(Geometry*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(Geometry*, void*, int*, int*);
};
struct SurfaceMethods {
    void* pad00[0x68 / 8];
    void (*SetColor)(Surface*, uint32);
    void (*SetColorComponents)(Surface*, int, int, int, int);
    void* pad78[(0x98 - 0x78) / 8];
    void (*DrawOutline)(Surface*, int, int, int, int);
    void* padA0[(0x158 - 0xa0) / 8];
    void (*SetTexture)(Surface*, int);
    void* pad160;
    void (*DrawTexture)(Surface*, int, int, int, int);
};
struct ButtonMethods {
    void* (*GetVPanel)(Button*);
    void* pad08[(0x8d0 - 8) / 8];
    bool (*IsFocused)(Button*);
    bool (*IsPressed)(Button*);
};
struct Geometry { GeometryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
#pragma pack(push, 1)
struct Button {
    ButtonMethods* methods;
    byte pad008[0x46b - 8];
    uint32 defaultColor;
    uint32 focusColor;
    uint32 pressColor;
    byte pad477;
    int defaultTexture;
    int focusTexture;
    int pressTexture;
};
#pragma pack(pop)

extern "C" Geometry* g_PanelSurface_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14093de00 symbol=FooterBitmapButton_Paint status=cleaned name=CFooterBitmapButton::vfunc_134 subsys=client_entities
extern "C" void FooterBitmapButton_Paint(Button* button) {
    int x, y, width, height;
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->GetPosition(geometry, button->methods->GetVPanel(button), &x, &y);
    geometry = g_PanelSurface_14D40B358;
    methods = geometry->methods;
    methods->GetSize(geometry, button->methods->GetVPanel(button), &width, &height);
    g_Surface_14D40B3B0->methods->SetColorComponents(g_Surface_14D40B3B0, 255, 255, 255, 255);
    int texture;
    if (button->methods->IsPressed(button)) {
        texture = button->pressTexture;
    } else if (button->methods->IsFocused(button)) {
        texture = button->focusTexture;
    } else {
        texture = button->defaultTexture;
    }
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, texture);
    g_Surface_14D40B3B0->methods->DrawTexture(g_Surface_14D40B3B0, 0, 0, width, height);
    uint32 color;
    if (button->methods->IsPressed(button)) {
        color = button->pressColor;
    } else if (button->methods->IsFocused(button)) {
        color = button->focusColor;
    } else {
        color = button->defaultColor;
    }
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    g_Surface_14D40B3B0->methods->DrawOutline(g_Surface_14D40B3B0, 0, 0, width, height);
}
