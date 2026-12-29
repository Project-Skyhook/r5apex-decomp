// Source Engine vgui: vgui::CheckButton::ApplySchemeSettings implementation.
#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slots[3];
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
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetSize)(Image*, int&, int&);
        void* unused;
        void (*SetSize)(Image*, int, int);
        void* reserved[33];
        void (*SetFont)(Image*, int);
    }* methods;
    byte pad[0x3c0 - 8];
    Color border1, border2, check, background;
};
struct CheckButton
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(CheckButton*);
        void* slots28[39];
        void (*SetFgColor)(CheckButton*, Color);
        void* slots68[9];
        void (*SetPaintBackgroundEnabled)(CheckButton*, bool);
        void* slots78[14];
        Color* (*GetColorOrDefault)(CheckButton*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(CheckButton*, Color*, const char*, Scheme*);
        void* slots94[148];
        void (*SetAlignment)(CheckButton*, int);
        void* slots243[18];
        void (*SetImage)(CheckButton*, int, Image*, int);
        void* slots262[43];
        void (*SetDefaultColor)(CheckButton*, Color, Color);
        void (*SetArmedColor)(CheckButton*, Color, Color);
        void (*SetDepressedColor)(CheckButton*, Color, Color);
    }* methods;
    byte pad[0xe0 - 8];
    Color fg, bg;
    byte pad2[0x35c - 0xe8];
    Color armedBg;
    byte pad3[0x46b - 0x360];
    Color toggleText;
    byte pad4[0x478 - 0x46f];
    Image* image;
    Color selectedFg, disabledFg, disabledBg, highlightFg;
};
extern "C" void ApplyButtonScheme_1404986D0(CheckButton*, Scheme*);
}


// @decomp va=0x14049aac0 symbol=CheckButton_ApplyScheme_14049AAC0 status=cleaned name=vgui::CheckButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CheckButton_ApplyScheme_14049AAC0(CheckButton* button, Scheme* scheme)
{
    ApplyButtonScheme_1404986D0(button, scheme);
    union { Color color; int height; };
    Color armed;
    Color depressed;
    union { Color other; int width; u64 storage; };
    button->toggleText = *button->methods->GetColor(button, &color, "ToggleButton.SelectedTextColor", scheme);
    auto methods = button->methods;
    Color bg = button->bg;
    methods->SetDefaultColor(button, *methods->GetColor(button, &color, "CheckButton.TextColor", scheme), bg);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->image->background = *button->methods->GetColorOrDefault(button, &color, "CheckButton.BgColor", color, scheme);
    color.r = 20; color.g = 20; color.b = 20; color.a = 255;
    button->image->border1 = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Border1", color, scheme);
    color.r = 90; color.g = 90; color.b = 90; color.a = 255;
    button->image->border2 = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Border2", color, scheme);
    color.r = 20; color.g = 20; color.b = 20; color.a = 255;
    button->image->check = *button->methods->GetColorOrDefault(button, &color, "CheckButton.Check", color, scheme);
    button->selectedFg = *button->methods->GetColorOrDefault(button, &other, "CheckButton.SelectedTextColor",
        *button->methods->GetColor(button, &color, "ControlText", scheme), scheme);
    color.r = 130; color.g = 130; color.b = 130; color.a = 255;
    button->disabledFg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.DisabledFgColor", color, scheme);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->disabledBg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.DisabledBgColor", color, scheme);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->methods->GetColorOrDefault(button, &armed, "CheckButton.ArmedBgColor", color, scheme);
    button->methods->SetArmedColor(button, button->fg, armed);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->methods->GetColorOrDefault(button, &depressed, "CheckButton.DepressedBgColor", color, scheme);
    button->methods->SetDepressedColor(button, button->fg, depressed);
    color.r = 62; color.g = 70; color.b = 55; color.a = 255;
    button->highlightFg = *button->methods->GetColorOrDefault(button, &color, "CheckButton.HighlightFgColor", color, scheme);

    button->methods->SetAlignment(button, 3);
    auto* imageMethods = button->image->methods;
    int font = scheme->methods->GetFont(scheme, "Marlett", button->methods->IsProportional(button));
    imageMethods->SetFont(button->image, font);
    Image* image = button->image;
    image->methods->GetSize(image, width, height);
    image->methods->SetSize(image, width, height);
    button->methods->SetImage(button, 0, button->image, 6);
    button->methods->SetPaintBackgroundEnabled(button, false);
}
