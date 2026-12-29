// @decomp-ltcg
// Source Engine vgui: vgui::Frame::ApplySchemeSettings implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Color;
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* (*Border)(Scheme*, const char*);
        int (*GetFont)(Scheme*, const char*, bool);
        void* slot4;
        Color* (*ColorFor)(Scheme*, Color*, const char*, Color);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<volatile unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};

struct Image
{
    struct Methods
    {
        void* reserved[2];
        void (*GetSize)(Image*, int&, int&);
        void* slot3;
        void (*SetSize)(Image*, int, int);
        void (*SetColor)(Image*, Color);
        void* unused[32];
        void (*SetFont)(Image*, int);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots1[26];
        bool (*IsProportional)(Panel*);
        void* slots28[38];
        void (*SetBgColor)(Panel*, Color);
        void* slots67[5];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73;
        void (*SetBorder)(Panel*, void*);
        void* slots75[17];
        Color* (*GetColorOrDefault)(Panel*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(Panel*, Color*, const char*, Scheme*);
        void* slots94[160];
        void (*SetFont)(Panel*, int);
    }* methods;

    byte reserved[0xb8];
    struct Override
    {
        void* name;
        Color* value;
        byte reserved[6];
        bool active;
    }* overrides;
    s64 capacity, grow;
    int count;
    byte pad[8];
    Color background;
    byte pad1[0x2da - 0xe8];
    Color titleBg, disabledBg, text, disabledText, focusBg, inactiveBg;
    byte pad2[6];
    Image* title;
    byte pad3[0x48];
    Panel* buttons[4];
    byte pad4[0x10];
    float transition, focusTransition;
    int insetX, insetY, titleX;
    byte pad5[12];
    int font;
    byte flags, style;

    FORCEINLINE void Apply(Color& target, const Color& value)
    {
        for (int i = 0; i < count; ++i)
            if (overrides[i].active && overrides[i].value == &target)
                return;
        target = value;
    }
};
extern "C" void ApplyPanelScheme_1404C98C0(Panel*, Scheme*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" void SetTitleVisible_1404A5640(Panel*, bool);
}

// @decomp va=0x1404A6860 symbol=Frame_ApplyScheme_1404A6860 status=cleaned name=vgui::Frame::ApplySchemeSettings subsys=vgui_and_input
extern "C" void Frame_ApplyScheme_1404A6860(Panel* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    {
        union { Color color; int height; };
        self->Apply(self->text, *self->methods->GetColor(self, &color, "FrameTitleBar.TextColor", scheme));
        self->Apply(self->titleBg, *self->methods->GetColor(self, &color, "FrameTitleBar.BgColor", scheme));
        self->Apply(self->disabledText, *self->methods->GetColor(self, &color, "FrameTitleBar.DisabledTextColor", scheme));
        self->Apply(self->disabledBg, *self->methods->GetColor(self, &color, "FrameTitleBar.DisabledBgColor", scheme));

        const char* name = (self->style & 8)
            ? scheme->methods->GetResourceString(scheme, "FrameTitleBar.SmallFont")
            : scheme->methods->GetResourceString(scheme, "FrameTitleBar.Font");
        int font = self->font;
        if (!font)
        {
            if (!name || !*name)
                name = "Default";
            font = scheme->methods->GetFont(scheme, name, self->methods->IsProportional(self));
        }
        self->title->methods->SetFont(self->title, font);
        {
            Image* title = self->title;
            int width;
            title->methods->GetSize(title, width, height);
            title->methods->SetSize(title, width, height);
        }

        int symbols = (self->style & 8)
            ? scheme->methods->GetFont(scheme, "MarlettSmall", self->methods->IsProportional(self))
            : scheme->methods->GetFont(scheme, "Marlett", self->methods->IsProportional(self));
        self->buttons[0]->methods->SetFont(self->buttons[0], symbols);
        self->buttons[1]->methods->SetFont(self->buttons[1], symbols);
        self->buttons[2]->methods->SetFont(self->buttons[2], symbols);
        self->buttons[3]->methods->SetFont(self->buttons[3], symbols);
        self->transition = static_cast<float>(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "Frame.TransitionEffectTime")));
        self->focusTransition = static_cast<float>(ParseDouble_1411B2F0C(scheme->methods->GetResourceString(scheme, "Frame.FocusTransitionEffectTime")));
        self->Apply(self->focusBg, *scheme->methods->ColorFor(scheme, &color, "Frame.BgColor", self->background));
        self->Apply(self->inactiveBg, *scheme->methods->ColorFor(scheme, &color, "Frame.OutOfFocusBgColor", self->focusBg));
    }
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.ClientInsetX"))
        self->insetX = ParseInteger_1411ADD80(inset);
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.ClientInsetY"))
        self->insetY = ParseInteger_1411ADD80(inset);
    if (auto inset = scheme->methods->GetResourceString(scheme, "Frame.TitleTextInsetX"))
        self->titleX = ParseInteger_1411ADD80(inset);
    self->methods->SetBgColor(self, self->focusBg);
    self->methods->SetBorder(self, scheme->methods->Border(scheme, "FrameBorder"));
    SetTitleVisible_1404A5640(self, (self->flags & 4) != 0);
}
