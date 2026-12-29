#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Button
{
    struct Methods
    {
        void* (*GetVPanel)(Button*);
        void* reserved[250];
        void (*SetRuiFont)(Button*, unsigned int);
    }* methods;
    byte pad[0x2f1];
    byte labelColor, activeColor, labelAlpha, activeAlpha;
    byte reserved[0x18c];
    bool settingsApplied;
    byte data[0x246];
    byte ruiSettings[0x90];
    bool label;
    byte pad2[3];
    int defaultHeight;
};

struct Surface
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(Surface*, void*, int*, int*);
        void* pad[44];
        void (*SetLayer)(Surface*, void*, int);
        void* unused[102];
        u16 (*GetRuiFont)(Surface*, const char*);
    }* methods;
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" void ApplyRuiSettings_140938260(byte*, Button*, Key*);
extern "C" void ApplyBaseSettings_140946BF0(Button*, Key*);
extern "C" void RefreshLabel_1404AE230(Button*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);

static FORCEINLINE int GetInt(Key* settings, const char* name, int fallback = 0)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
    {
        switch (key->type)
        {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            return 0;
        default:
            return key->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x140938ee0 symbol=GridButton_ApplySettings status=cleaned name=GridButton::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_ApplySettings(Button* button, Key* settings)
{
    Surface* panelSurface = g_PanelSurface_14D40B358;
    auto* panelMethods = panelSurface->methods;
    panelMethods->SetLayer(panelSurface, button->methods->GetVPanel(button), 5);
    ApplyRuiSettings_140938260(button->ruiSettings, button, settings);
    ApplyBaseSettings_140946BF0(button, settings);

    int label = GetInt(settings, "behave_as_label");
    button->label = label != 0;
    if (label)
    {
        int wide, tall;
        Surface* surface = g_PanelSurface_14D40B358;
        auto* methods = surface->methods;
        methods->GetSize(surface, button->methods->GetVPanel(button), &wide, &tall);
        int height = GetInt(settings, "ruiDefaultHeight", tall);
        surface = g_Surface_14D40B3B0;
        button->defaultHeight = height;
        methods = surface->methods;
        surface = reinterpret_cast<Surface*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)surface)));
        u16 font = methods->GetRuiFont(surface, GetString_140474AE0(settings, "ruiFont", ""));
        button->methods->SetRuiFont(button, font);
        button->activeColor = button->labelColor;
        button->activeAlpha = button->labelAlpha;
        RefreshLabel_1404AE230(button);
    }
    button->settingsApplied = true;
}
