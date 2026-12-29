// VGUI: applies scheme colors and dimensions to vgui::ScrollBar.
#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot;
        const char* (*Setting)(Scheme*, const char*);
    }* methods;
};
struct Arrow
{
    struct Methods
    {
        void* slots[243];
        void (*SetInset)(Arrow*, int, int);
        void (*GetInset)(Arrow*, int&, int&);
    }* methods;
};
struct Slider
{
    struct Methods
    {
        void* slots[241];
        bool (*Vertical)(Slider*);
    }* methods;
};
struct ScrollBar
{
    struct Methods
    {
        void* (*Handle)(ScrollBar*);
        void* slots[25];
        int (*GetScheme)(ScrollBar*);
        bool (*Proportional)(ScrollBar*);
        void* slots2[217];
        bool (*Vertical)(ScrollBar*);
        void* slots3[14];
        void (*Layout)(ScrollBar*);
    }* methods;
    byte pad[0x278];
    Arrow* up;
    Arrow* down;
    Slider* slider;
};
struct Panels
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Panels*, void*, int, int);
        void (*GetSize)(Panels*, void*, int&, int&);
    }* methods;
};
struct Schemes
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(Schemes*, int, int);
    }* methods;
};
extern "C" Schemes* g_Schemes_14D40B3A8;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void ApplyPanel_1404C98C0(ScrollBar*, Scheme*);
extern "C" int Height_1404C8D40(ScrollBar*);
extern "C" void SetSize_1404C3890(ScrollBar*, int, int);
extern "C" int ParseInt_1411ADD80(const char*);
static FORCEINLINE int Scaled(ScrollBar* self, const char* value)
{
    int size = ParseInt_1411ADD80(value);
    if (self->methods->Proportional(self))
    {
        auto schemes = g_Schemes_14D40B3A8;
        auto methods = schemes->methods;
        size = methods->Scale(schemes, self->methods->GetScheme(self), size);
    }
    return size;
}
}

// @decomp va=0x1404e4140 symbol=ScrollBar_ApplyScheme_1404E4140 status=cleaned name=vgui::ScrollBar::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_ApplyScheme_1404E4140(ScrollBar* self, Scheme* scheme)
{
    ApplyPanel_1404C98C0(self, scheme);
    if (auto value = scheme->methods->Setting(scheme, "ScrollBar.Wide"))
    {
        int size = Scaled(self, value);
        if (self->slider && self->slider->methods->Vertical(self->slider))
            SetSize_1404C3890(self, size, Height_1404C8D40(self));
        else
        {
            int width, height;
            auto panels = g_Panels_14D40B358;
            auto methods = panels->methods;
            methods->GetSize(panels, self->methods->Handle(self), width, height);
            panels = g_Panels_14D40B358;
            methods = panels->methods;
            int original = width;
            methods->SetSize(panels, self->methods->Handle(self), original, size);
        }
    }
    auto inset = scheme->methods->Setting(scheme, "ScrollBar.VerticalButtonInsetX");
    if (inset && self->methods->Vertical(self))
    {
        int x, y;
        int offset = Scaled(self, inset);
        self->up->methods->GetInset(self->up, x, y);
        self->up->methods->SetInset(self->up, offset, y);
        self->down->methods->GetInset(self->down, x, y);
        self->down->methods->SetInset(self->down, offset, y);
    }
    self->methods->Layout(self);
}
