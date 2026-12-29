// Source Engine vgui: vgui::ScrollBarSlider::ApplySchemeSettings implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Slider
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(Slider*);
        bool (*IsProportional)(Slider*);
        void* slots28[38];
        void (*SetBgColor)(Slider*, Color);
        void (*SetFgColor)(Slider*, Color);
        void* slots68[24];
        Color* (*GetColorOrDefault)(Slider*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Slider*, Color*, const char*, Scheme*);
    }* methods;
    byte reserved[0xe4 - 8];
    Color bg;
    byte pad[0x2ac - 0xe8];
    int inset;
    void* borders[3];
    Color focus, drag;
};
struct SchemeManager
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};
extern "C" void ApplyPanelScheme_1404C98C0(Slider*, Scheme*);
extern "C" s64 ParseInteger_14047C560(const char*);
extern "C" SchemeManager* g_Schemes_14D40B3A8;
extern "C" const char* g_BorderNames_141314F60[3];
}

// @decomp va=0x1404e5890 symbol=ScrollBarSlider_ApplyScheme_1404E5890 status=cleaned name=vgui::ScrollBarSlider::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_ApplyScheme_1404E5890(Slider* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    Color color;
    self->methods->SetFgColor(self, *self->methods->GetColor(self, &color, "ScrollBarSlider.FgColor", scheme));
    self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "ScrollBarSlider.BgColor", scheme));
    self->focus = *self->methods->GetColorOrDefault(self, &color, "ScrollBarSlider.NobFocusColor", self->bg, scheme);
    self->drag = *self->methods->GetColorOrDefault(self, &color, "ScrollBarSlider.NobDragColor", self->bg, scheme);

    void* fallback = scheme->methods->Border(scheme, "ButtonBorder");
    if (void* border = scheme->methods->Border(scheme, "ScrollBarSliderBorder"))
        fallback = border;
    for (int i = 0; i < 3; ++i)
    {
        void* border = scheme->methods->Border(scheme, g_BorderNames_141314F60[i]);
        self->borders[i] = border ? border : fallback;
    }

    const char* value = scheme->methods->GetResourceString(scheme, "ScrollBarSlider.Inset");
    if (value)
    {
        int inset = int(ParseInteger_14047C560(value));
        if (self->methods->IsProportional(self))
        {
            SchemeManager* manager = g_Schemes_14D40B3A8;
            inset = manager->methods->Scale(manager, self->methods->GetScheme(self), inset);
        }
        self->inset = inset > 0 ? inset : 0;
    }
}
