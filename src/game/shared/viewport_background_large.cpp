// Source Engine: Constructs the viewport background panel and initializes its vtables.
#include "tier0/platform.h"

namespace
{
struct Panel;
struct SchemeManager;
struct SchemeTable
{
    void* unused[5];
    int (*GetScheme)(SchemeManager*, const char*);
};
struct SchemeManager { SchemeTable* table; };

struct PanelTable
{
    void* unused[90];
    void (*SetScheme)(Panel*, int);
    void* pad[185];
    void (*SetPaintEnabled)(Panel*, bool);
    void (*SetPaintBackgroundEnabled)(Panel*, bool);
    void (*SetPaintBorderEnabled)(Panel*, bool);
    void* reserved;
    void (*SetPostChildPaintEnabled)(Panel*, bool);
};

struct Panel
{
    PanelTable* table;
    byte pad[0x39C - 8];
    byte flags;
};

extern "C" SchemeManager* g_Scheme_14D40B3A8;
extern "C" PanelTable g_BackgroundTable_1414BBD40;
extern "C" void PanelCtor_1404A3B70(Panel*, Panel*, const char*, bool, bool);
extern "C" void PanelInit_1404A4D60(Panel*);
extern "C" void SetVisible_1404CDFD0(Panel*, bool);
}

// @decomp va=0x140a6bca0 symbol=ViewportBackground_Ctor_140A6BCA0 status=cleaned name=ViewportBackground_Ctor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Panel* ViewportBackground_Ctor_140A6BCA0(Panel* self)
{
    PanelCtor_1404A3B70(self, nullptr, "ViewPortBackGround", true, true);
    auto scheme = g_Scheme_14D40B3A8;
    self->table = &g_BackgroundTable_1414BBD40;
    if (scheme->table->GetScheme(scheme, "ClientScheme"))
        self->table->SetScheme(self, g_Scheme_14D40B3A8->table->GetScheme(g_Scheme_14D40B3A8, "ClientScheme"));

    self->flags &= ~0x20;
    self->table->SetPaintEnabled(self, false);
    self->table->SetPaintBackgroundEnabled(self, false);
    self->table->SetPaintBorderEnabled(self, false);
    self->table->SetPostChildPaintEnabled(self, false);
    self->flags &= ~3;
    PanelInit_1404A4D60(self);
    SetVisible_1404CDFD0(self, true);
    return self;
}
