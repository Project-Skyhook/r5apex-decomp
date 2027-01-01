#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct Color
{
    byte r, g, b, a;

    Color(byte red, byte green, byte blue, byte alpha) : r(red), g(green), b(blue), a(alpha) {}
};

struct Scheme;
struct URLButton
{
    struct Methods
    {
        void* reserved[72];
        void (*InvalidateLayout)(URLButton*, bool, bool);
        void* pad[19];
        Color* (*GetSchemeColor)(URLButton*, Color*, const char*, Color, Scheme*);
    }* methods;
    byte pad[0x32c];
    Color textColor;
    Color backgroundColor;
};

extern "C" void Label_Scheme_1404ACC20(URLButton*, Scheme*);
}

// @decomp va=0x140925b80 symbol=URLButton_ApplySchemeSettings status=cleaned name=vgui::URLButton::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_ApplySchemeSettings(URLButton* button, Scheme* scheme)
{
    Label_Scheme_1404ACC20(button, scheme);
    {
        Color color(255, 255, 255, 255);
        button->textColor = *button->methods->GetSchemeColor(button, &color, "Button.TextColor", color, scheme);
    }
    {
        auto* receiver = PointerOps::ThroughSimd(button);
        auto* methods = receiver->methods;
        Color color(0, 0, 0, 255);
        button->backgroundColor = *methods->GetSchemeColor(receiver, &color, "Button.BgColor", color, scheme);
    }
    PointerOps::ThroughCarry(button)->methods->InvalidateLayout(PointerOps::ThroughCarry(button), false, false);
}
