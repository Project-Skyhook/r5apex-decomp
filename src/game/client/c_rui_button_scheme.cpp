#include "tier0/pointer_bits.h"
#include "gameui/base_mod_hybrid_button.h"
#include <stdlib.h>

namespace
{
using HybridButtonUI::Panel;
struct Scheme;
struct PanelSurface;
struct Surface;
struct SymbolTable;
struct SchemeMethods
{
    void* pad00;
    const char* (*Read)(Scheme*, const char*);
};
struct PanelSurfaceMethods
{
    void* pad00[0x1c8 / 8];
    void (*SetCursorPriority)(PanelSurface*, void*, int);
};
struct SurfaceMethods
{
    void* pad00[0x130 / 8];
    int (*FindTexture)(Surface*, const char*);
    void* pad138;
    void (*LoadTexture)(Surface*, int, const char*, int, bool);
    void* pad148[(0x1a0 - 0x148) / 8];
    int (*CreateTexture)(Surface*, bool);
};
struct Button : Panel
{
    byte pad280[0x4a4 - sizeof(Panel)];
    u16 schemeName;
    u16 styleName;
    byte pad4a8[8];
    int downTexture;
    int arrowTexture;
};
static_assert(offsetof(Button, schemeName) == 0x4a4, "Scheme symbol offset");
static_assert(offsetof(Button, downTexture) == 0x4b0, "Texture index offset");

struct Scheme { SchemeMethods* methods; };
struct PanelSurface { PanelSurfaceMethods* methods; };
struct Surface { SurfaceMethods* methods; };

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" SymbolTable* g_SymbolTable_14D40E7D0;
extern "C" void Button_ApplySchemeSettings_1404986D0(Button*, Scheme*);
extern "C" void GlobalTable47f_InitOnce_w6e();
extern "C" const char* GetNetworkSymbolName_14033D690(SymbolTable*, const u16*);
extern "C" void HudKVTarget_ApplySettings(Button*, Scheme*, const char*, const char*);

static FORCEINLINE void LoadTexture(int& id, const char* texture)
{
    Surface* surface = g_Surface_14D40B3B0;
    int found = surface->methods->FindTexture(surface, texture);
    id = found;
    if (found == -1)
    {
        surface = g_Surface_14D40B3B0;
        int created = surface->methods->CreateTexture(surface, false);
        surface = g_Surface_14D40B3B0;
        id = created;
        surface->methods->LoadTexture(surface, created, texture, 1, false);
    }
}

static FORCEINLINE void ApplyButtonScheme(Button* button, Scheme* scheme)
{
    Button_ApplySchemeSettings_1404986D0(button, scheme);
    LoadTexture(button->downTexture, "vgui/icon_arrow_down");
    LoadTexture(button->arrowTexture, "vgui/icon_arrow");
    const char* textureNames[2];
    {
        u16 symbol = button->styleName;
        GlobalTable47f_InitOnce_w6e();
        textureNames[1] = GetNetworkSymbolName_14033D690(g_SymbolTable_14D40E7D0, &symbol);
        symbol = button->schemeName;
        GlobalTable47f_InitOnce_w6e();
        textureNames[0] = GetNetworkSymbolName_14033D690(g_SymbolTable_14D40E7D0, &symbol);
    }
    HudKVTarget_ApplySettings(button, scheme, PointerOps::ThroughSimd(textureNames[0]), textureNames[1]);
}
}

// @decomp va=0x14092f140 symbol=RuiButton_ApplySchemeSettings size=399 status=cleaned name=RuiButton::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiButton_ApplySchemeSettings(Button* button, Scheme* scheme)
{
    PanelSurface* panels = g_PanelSurface_14D40B358;
    PanelSurfaceMethods* methods = panels->methods;
    const int priority = atoi(scheme->methods->Read(scheme, "RuiButton.CursorPriority"));
    methods->SetCursorPriority(panels, button->methods->Handle(button), priority);
    ApplyButtonScheme(button, scheme);
}

// @decomp va=0x1409469d0 symbol=HybridButton_ApplySchemeSettings size=319 status=cleaned name=BaseModUI::BaseModHybridButton::ApplySchemeSettings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HybridButton_ApplySchemeSettings(Button* button, Scheme* scheme)
{
    ApplyButtonScheme(button, scheme);
}
