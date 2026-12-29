#include <new>
#include "tier0/platform.h"

namespace
{
struct Button;
struct Surface;
struct Scheme;
struct SurfaceMethods
{
    void* pad00[0x130 / 8];
    int (*FindTexture)(Surface*, const char*);
    void* pad138;
    void (*LoadTexture)(Surface*, int, const char*, int, bool);
    void* pad148[(0x1a0 - 0x148) / 8];
    int (*CreateTexture)(Surface*, bool);
};
struct ButtonMethods
{
    void* pad00[0x2e8 / 8];
    uint32* (*GetSchemeColor)(Button*, uint32*, const char*, Scheme*);
};
struct Surface { SurfaceMethods* methods; };
#pragma pack(push, 1)
struct Color
{
    uint32 rgba;
};
struct Button
{
    ButtonMethods* methods;
    byte pad008[0x46b - 8];
    Color defaultColor;
    Color focusColor;
    Color pressColor;
    byte pad477;
    int defaultTexture;
    int focusTexture;
    int pressTexture;
};
#pragma pack(pop)

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Button_ApplySchemeSettings_1404986D0(Button*, Scheme*);

static FORCEINLINE int LoadTexture(Surface* surface, const char* texture)
{
    int id = surface->methods->FindTexture(surface, texture);
    if (id == -1)
    {
        surface = g_Surface_14D40B3B0;
        id = surface->methods->CreateTexture(surface, false);
        surface = g_Surface_14D40B3B0;
        surface->methods->LoadTexture(surface, id, texture, 1, false);
    }
    return id;
}
}

// @decomp va=0x14093dc50 symbol=FooterBitmapButton_ApplySchemeSettings status=cleaned name=CFooterBitmapButton::ApplySchemeSettings subsys=client_entities
extern "C" void FooterBitmapButton_ApplySchemeSettings(Button* button, Scheme* scheme)
{
    Button_ApplySchemeSettings_1404986D0(button, scheme);
    int normal = LoadTexture(g_Surface_14D40B3B0, "vgui/btn_bg");
    Surface* surface = g_Surface_14D40B3B0;
    const char* focusPath = "vgui/btn_bg_over";
    button->defaultTexture = normal;
    int focus = LoadTexture(surface, focusPath);
    surface = g_Surface_14D40B3B0;
    const char* pressPath = "vgui/btn_bg_click";
    button->focusTexture = focus;
    int press = LoadTexture(surface, pressPath);
    button->pressTexture = press;
    uint32 color;
    new (&button->defaultColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderColor", scheme)};
    new (&button->focusColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderArmedColor", scheme)};
    new (&button->pressColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderDepressedColor", scheme)};
}
