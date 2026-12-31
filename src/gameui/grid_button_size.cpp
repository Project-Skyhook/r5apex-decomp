// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
#include "vgui/panel_access.h"

namespace
{
struct FontInfo
{
    byte pad[0x32c];
    u16 font;
    int flags;
};

struct Button
{
    struct Methods
    {
        void* (*GetVPanel)(Button*);
        void* reserved[239];
        void (*GetText)(Button*, char*, int);
    }* methods;
    byte pad[0x280];
    FontInfo* fontInfo;
    byte reserved[0x4d0];
    bool scaleLabel;
    byte padding[3];
    int defaultHeight;
};

struct Surface
{
    struct Methods
    {
        void* reserved[96];
        void (*MeasureText)(Surface*, u16, const char*, int, bool, int*, int*);
    }* methods;
};

static_assert(offsetof(Button, fontInfo) == 0x288, "Text image offset");
static_assert(offsetof(Button, defaultHeight) == 0x764, "Default height offset");

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Button_GetContentSize_1404AB3A0(Button*, int*, int*);
}

// @decomp va=0x140939100 symbol=GridButton_GetContentSize status=cleaned name=GridButton::GetContentSize subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_GetContentSize(Button* button, int* wide, int* tall)
{
    if (!button->scaleLabel)
    {
        Button_GetContentSize_1404AB3A0(button, wide, tall);
        return;
    }
    int panelWide, panelTall;
    auto* panelSurface = PanelAccess::g_Manager_14D40B358;
    auto* panelMethods = panelSurface->methods;
    panelMethods->GetSize(panelSurface, button->methods->GetVPanel(button), &panelWide, &panelTall);
    *tall = panelTall;

    char text[512];
    int flags = button->fontInfo->flags;
    float scaledTall = static_cast<float>(panelTall);
    float baseHeight = static_cast<float>(button->defaultHeight);
    float scale = scaledTall / baseHeight;
    button->methods->GetText(button, text, sizeof(text));

    int textWide, textTall;
    g_Surface_14D40B3B0->methods->MeasureText(g_Surface_14D40B3B0, button->fontInfo->font, text, flags, false, &textWide, &textTall);
    *wide = static_cast<int>(float(textWide) * scale);
}
