// Source Engine game/shared: CIconPanel::IconPanel_Settings and CIconPanel::IconPanelApplyScheme helpers.
#include "tier0/platform.h"

namespace
{
struct Icon
{
    byte reserved[0xa0];
    int left, right, top, bottom;
};
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
        byte reserved[0x210];
        void (*SetForegroundColor)(Panel*, u32);
    }* methods;
    byte reserved[0x280 - 8];
    Icon* icon;
    char name[128];
    bool scale;
    byte pad;
    byte color[4];
};
struct Scheme
{
    struct Methods
    {
        byte reserved[0x28];
        u32* (*GetColor)(Scheme*, volatile u32*, const char*, u32);
    }* methods;
};
struct Key
{
    byte reserved[8];
    const char* text;
    const wchar_t* wide;
    union { int number; float real; };
    byte pad[12];
    signed char type;
};
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" Icon* GetIcon_1406F1B50(void*, const char*);
extern "C" Key* Find_1404744E0(Key*, const char*, bool);
extern "C" int WideToInt_1411ADD54(const wchar_t*);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" void ApplyScheme_1404C98C0(Panel*, Scheme*);
extern "C" const char g_ForegroundColorKey_141397E78[];
extern "C" void ApplySettings_1404CA510(Panel*, Key*);
extern "C" byte g_Hud_1422CD610[];

static FORCEINLINE int ReadInt(Key* key)
{
    if (key)
    switch (key->type)
    {
    case 1: return ToInt_1411ADD80(key->text);
    case 3: return int(key->real);
    case 5: return WideToInt_1411ADD54(key->wide);
    case 7: break;
    default: return key->number;
    }
    return 0;
}
}

// @decomp va=0x140a6e090 symbol=IconPanel_Settings_140A6E090 status=cleaned name=CIconPanel::IconPanel_Settings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IconPanel_Settings_140A6E090(Panel* panel, Key* settings)
{
    const char* name = GetString_140474AE0(settings, "icon", "");
    Copy_1411BD6D0(panel->name, name, 128);
    panel->name[127] = 0;
    panel->icon = GetIcon_1406F1B50(g_Hud_1422CD610, panel->name);
    panel->scale = ReadInt(Find_1404744E0(settings, "scaleImage", false)) != 0;
    ApplySettings_1404CA510(panel, settings);
}


// @decomp va=0x140a6e250 symbol=IconPanelApplyScheme_140A6E250 status=cleaned name=CIconPanel::IconPanelApplyScheme subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IconPanelApplyScheme_140A6E250(Panel* panel, Scheme* scheme)
{
    ApplyScheme_1404C98C0(panel, scheme);
    if (*panel->name)
        panel->icon = GetIcon_1406F1B50(g_Hud_1422CD610, panel->name);

    auto* schemeMethods = scheme->methods;
    auto* methods = panel->methods;
    volatile u32 color = 0xffffffffu;
    const u32* selected = schemeMethods->GetColor(scheme, &color, g_ForegroundColorKey_141397E78, color);
    methods->SetForegroundColor(panel, *selected);
}
