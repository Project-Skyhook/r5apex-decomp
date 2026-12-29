// Source Engine vgui: vgui::ListPanel::ApplySettings implementation.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct ListPanel
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(ListPanel*);
        bool (*IsProportional)(ListPanel*);
        void* slots1[215];
        void (*SetHeaderHeight)(ListPanel*, int);
        void* slots2[36];
        void (*SetFont)(ListPanel*, u32);
    }* methods;
    byte reserved[0x37d];
    byte flags;
    byte reserved2[6];
    int rowHeight;
};
struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, u32);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        u32 (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void PanelSettings_1404CA510(ListPanel*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x1404b5a50 symbol=ListPanel_ApplySettings_1404B5A50 status=cleaned name=vgui::ListPanel::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ApplySettings_1404B5A50(ListPanel* panel, KeyValues* settings)
{
    PanelSettings_1404CA510(panel, settings);
    auto manager = g_SchemeManager_14D40B3A8;
    auto methods = manager->methods;
    auto scheme = methods->GetScheme(manager, panel->methods->GetScheme(panel));
    auto fontName = GetString_140474AE0(settings, "font", "");
    if (fontName && *fontName)
    {
        auto schemeMethods = scheme->methods;
        const u32 font = schemeMethods->GetFont(scheme, fontName, panel->methods->IsProportional(panel));
        panel->methods->SetFont(panel, font);
        auto surface = g_Surface_14D40B3B0;
        const int height = surface->methods->GetFontTall(surface, font);
        panel->methods->SetHeaderHeight(panel, height);
        panel->flags |= 1;
        panel->rowHeight = height + 2;
    }
    else
        panel->flags &= ~1;

    auto headerHeight = FindKey_1404744E0(settings, "headerHeight", false);
    if (headerHeight)
    {
        int height = ReadInt(headerHeight);
        if (height != 0)
            panel->methods->SetHeaderHeight(panel, height);
    }
    auto rowHeight = FindKey_1404744E0(settings, "rowHeight", false);
    if (rowHeight)
    {
        const int height = ReadInt(rowHeight);
        if (height != 0)
            panel->rowHeight = height;
    }
}

