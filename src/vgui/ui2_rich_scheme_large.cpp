// Source Engine vgui: vgui::RichTextCommon::ApplySchemeSettings implementation.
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
        void* slot2;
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
struct RichText
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(RichText*);
        void* slots28[38];
        void (*SetBgColor)(RichText*, Color);
        void (*SetFgColor)(RichText*, Color);
        void* slots68[24];
        Color* (*GetColorOrDefault)(RichText*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(RichText*, Color*, const char*, Scheme*);
        void* slots94[180];
        void (*SetInset)(RichText*, int, int);
    }* methods;
    byte reserved[0xe0 - 8];
    Color fg;
    byte pad[0x314 - 0xe4];
    int font, underline;
    byte pad2[0x348 - 0x31c];
    Color selectionBg, selectionFg;
};
extern "C" void ApplyPanelScheme_1404C98C0(RichText*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1404dac80 symbol=RichText_ApplyScheme_1404DAC80 status=cleaned name=vgui::RichTextCommon::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_ApplyScheme_1404DAC80(RichText* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    self->font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
    self->underline = scheme->methods->GetFont(scheme, "DefaultUnderline", self->methods->IsProportional(self));
    Color color;
    self->methods->SetFgColor(self, *self->methods->GetColor(self, &color, "RichText.TextColor", scheme));
    self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "RichText.BgColor", scheme));
    self->selectionFg = *self->methods->GetColorOrDefault(self, &color, "RichText.SelectedTextColor", self->fg, scheme);
    self->selectionBg = *self->methods->GetColor(self, &color, "RichText.SelectedBgColor", scheme);
    if (strlen(scheme->methods->GetResourceString(scheme, "RichText.InsetX")))
    {
        self->methods->SetInset(self, ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "RichText.InsetX")),
            ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "RichText.InsetY")));
    }
}
