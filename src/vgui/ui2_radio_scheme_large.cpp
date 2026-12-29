// Source Engine vgui: vgui::RadioButton::ApplySchemeSettings implementation.
#include "tier0/platform.h"

namespace
{
struct Scheme;
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Image
{
    struct Methods
    {
        void* reserved[34];
        void (*ApplyScheme)(Image*, Scheme*, bool);
    }* methods;
};
struct RadioButton
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(RadioButton*);
        void* slots28[39];
        void (*SetFgColor)(RadioButton*, Color);
        void* slots68[9];
        void (*SetPaintBackgroundEnabled)(RadioButton*, bool);
        void* slots78[14];
        Color* (*GetColorOrDefault)(RadioButton*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(RadioButton*, Color*, const char*, Scheme*);
        void* slots94[148];
        void (*SetAlignment)(RadioButton*, int);
        void* slots243[18];
        void (*SetImage)(RadioButton*, int, Image*, int);
        void* slots262[43];
        void (*SetDefaultColor)(RadioButton*, Color, Color);
        void (*SetArmedColor)(RadioButton*, Color, Color);
    }* methods;
    byte pad[0xe0 - 8];
    Color fg, bg;
    byte pad2[0x35c - 0xe8];
    Color armedBg;
    byte pad3[0x46b - 0x360];
    Color toggleText;
    byte pad4[0x478 - 0x46f];
    Image* image;
    int reserved;
    Color selectedFg;
};
extern "C" void ApplyButtonScheme_1404986D0(RadioButton*, Scheme*);
}

// @decomp va=0x1404d91b0 symbol=RadioButton_ApplyScheme_1404D91B0 status=cleaned name=vgui::RadioButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_ApplyScheme_1404D91B0(RadioButton* button, Scheme* scheme)
{
    ApplyButtonScheme_1404986D0(button, scheme);
    {
        Color color, other;
        button->toggleText = *button->methods->GetColor(button, &color, "ToggleButton.SelectedTextColor", scheme);
        button->image->methods->ApplyScheme(button->image, scheme, button->methods->IsProportional(button));
        button->methods->SetFgColor(button, *button->methods->GetColor(button, &color, "RadioButton.TextColor", scheme));
        button->selectedFg = *button->methods->GetColorOrDefault(button, &other, "RadioButton.SelectedTextColor",
            *button->methods->GetColor(button, &color, "ControlText", scheme), scheme);
        button->methods->SetDefaultColor(button, button->fg, button->bg);
        auto* methods = button->methods;
        Color armed = button->armedBg;
        methods->SetArmedColor(button, *button->methods->GetColor(button, &color, "RadioButton.ArmedTextColor", scheme), armed);
    }
    button->methods->SetAlignment(button, 3);
    button->methods->SetImage(button, 0, button->image, 0);
    return button->methods->SetPaintBackgroundEnabled(button, false);
}
