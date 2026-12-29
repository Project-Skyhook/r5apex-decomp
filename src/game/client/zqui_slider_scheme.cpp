// Client UI: applies scheme colors and styling to BaseModUI::SliderControl.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Color
{
    u32 packed;
    Color() {}
    Color& operator=(const Color& value)
    {
        packed = value.packed;
        return *this;
    }
};

struct SliderLabel
{
    struct Methods
    {
        void* slots0[66];
        void (*SetBackgroundColor)(SliderLabel*, u32);
        void (*SetForegroundColor)(SliderLabel*, u32);
        void* slots1[6];
        void (*SetPaintBackground)(SliderLabel*, bool);
    }* methods;
};

struct SliderControl
{
    struct Methods
    {
        void* (*Handle)(SliderControl*);
    }* methods;
    byte reserved[0x2e0];
    SliderLabel* foregroundLabel;
    SliderLabel* markLabel;
    Color mark, markFocus;
    Color foreground, foregroundFocus;
    Color background, backgroundFocus;
    byte reserved2[0x54];
    int insetX;
};

struct Scheme
{
    virtual void Reserved0() = 0;
    virtual const char* GetResource(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual Color GetColor(const char*, Color) = 0;
};

struct Surface
{
    struct Methods
    {
        void* slots[11];
        int (*Scale)(Surface*, int);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* slots[57];
        void (*SetCursorPriority)(PanelManager*, void*, int);
    }* methods;
};

extern "C" Surface* g_SchemeManager_14D40B3A8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_ApplySchemeSettings_1404C98C0(SliderControl*, Scheme*);
extern "C" int ParseInteger_1411ADD80(const char*);
}

// @decomp va=0x14094ee50 symbol=SliderControl_ApplySchemeSettings_14094EE50 status=cleaned name=BaseModUI::SliderControl::ApplySchemeSettings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_ApplySchemeSettings_14094EE50(SliderControl* slider, Scheme* scheme)
{
    Panel_ApplySchemeSettings_1404C98C0(slider, scheme);
    slider->mark = scheme->GetColor("SliderControl.MarkColor", slider->mark);
    slider->markFocus = scheme->GetColor("SliderControl.MarkFocusColor", slider->markFocus);
    slider->foreground = scheme->GetColor("SliderControl.ForegroundColor", slider->foreground);
    slider->foregroundFocus = scheme->GetColor("SliderControl.ForegroundFocusColor", slider->foregroundFocus);
    slider->background = scheme->GetColor("SliderControl.BackgroundColor", slider->background);
    slider->backgroundFocus = scheme->GetColor("SliderControl.BackgroundFocusColor", slider->backgroundFocus);

    auto schemeManager = g_SchemeManager_14D40B3A8;
    auto schemeMethods = schemeManager->methods;
    slider->insetX = schemeMethods->Scale(schemeManager, ParseInteger_1411ADD80(scheme->GetResource("SliderControl.InsetX")));

    if (slider->foregroundLabel)
    {
        slider->foregroundLabel->methods->SetForegroundColor(slider->foregroundLabel, slider->foreground.packed);
        slider->foregroundLabel->methods->SetBackgroundColor(slider->foregroundLabel, slider->background.packed);
        slider->foregroundLabel->methods->SetPaintBackground(slider->foregroundLabel, false);
    }
    if (slider->markLabel)
        slider->markLabel->methods->SetForegroundColor(slider->markLabel, slider->mark.packed);

    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    auto priority = ParseInteger_1411ADD80(scheme->GetResource("SliderControl.CursorPriority"));
    methods->SetCursorPriority(manager, slider->methods->Handle(slider), priority);
}
