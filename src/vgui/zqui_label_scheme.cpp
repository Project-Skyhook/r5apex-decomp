// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Table
    {
        void* slot;
        const char* (*Resource)(Scheme*, const char*);
        void* gap;
        int (*Font)(Scheme*, const char*, bool);
    }* methods;
};
struct Image
{
    struct Table
    {
        void* pad[2];
        void (*Content)(Image*, int&, int&);
        void* gap;
        void (*SetSize)(Image*, int, int);
    }* methods;
    byte pad[0x320];
    bool dirty;
};
struct Panels
{
    struct Table
    {
        void* pad[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* gap[44];
        void (*Priority)(Panels*, void*, int);
    }* methods;
};
struct Entry { Image* image; s64 data; };
struct Label
{
    struct Table
    {
        void* (*Handle)(Label*);
        void* pad[26];
        bool (*Proportional)(Label*);
        void* gap[38];
        void (*Background)(Label*, u32);
        void (*Foreground)(Label*, u32);
        void* gap2[25];
        u32* (*Color)(Label*, u32*, const char*, Scheme*);
        void* gap3[151];
        void (*Disabled1)(Label*, u32);
        void (*Disabled2)(Label*, u32);
        void* gap4[3];
        bool (*RuiFont)(Label*, const char*);
        void* slot;
        void (*RuiHeight)(Label*, int);
        void* slot2;
        void (*SetFont)(Label*, int);
        int (*Font)(Label*);
    }* methods;
    byte pad[0x280];
    Image* image;
    Entry* entries;
    s64 capacity, grow;
    int count;
    int gap;
    int x, y;
    byte gap2[8];
    u32 selected;
    int index, style;
    byte gap3[0x14];
    const char* font;
    const char* xbox;
    int xboxFont;
    byte gap4[2];
    bool wrap, center, unused, wide, doWide, tall, doTall;
    byte gap5[3];
    u16 rui;
    int height;
};
static FORCEINLINE u32 Get(Label* self, const char* name, Scheme* scheme)
{
    u32 temp;
    return *self->methods->Color(self, &temp, name, scheme);
}
extern "C" Panels* panels_14D40B358;
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" void Base_1404C98C0(Label*, Scheme*);
extern "C" void Wrap_140500DC0(Image*);
extern "C" void Layout_1404AE230(Label*);
}

// @decomp va=0x1404ACC20 symbol=Label_Scheme_1404ACC20 status=cleaned name=vgui::Label::ApplySchemeSettings subsys=vgui_and_input
extern "C" void Label_Scheme_1404ACC20(Label* self, Scheme* scheme)
{
    Base_1404C98C0(self, scheme);
    if (!self->rui)
        self->methods->RuiFont(self, scheme->methods->Resource(scheme, "Label.RuiFont"));
    if (!self->height)
        self->methods->RuiHeight(self, ParseInteger_1411ADD80(scheme->methods->Resource(scheme, "Label.RuiFontHeight")));
    if (self->font && !self->methods->RuiFont(self, self->font))
        self->methods->SetFont(self, scheme->methods->Font(scheme, self->font, self->methods->Proportional(self)));
    if (!self->methods->Font(self))
        self->methods->SetFont(self, scheme->methods->Font(scheme, "Default", self->methods->Proportional(self)));
    self->xboxFont = self->xbox ? scheme->methods->Font(scheme, self->xbox, self->methods->Proportional(self)) : 0;
    if (!self->wrap && !self->center)
    {
        int w, h;
        self->image->methods->Content(self->image, w, h);
        self->image->methods->SetSize(self->image, w, h);
        self->image->dirty = false;
    }
    else
    {
        int w, h;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, self->methods->Handle(self), w, h);
        w -= self->x;
        self->image->methods->SetSize(self->image, w, h);
        Wrap_140500DC0(self->image);
    }
    self->doWide = self->wide;
    self->doTall = self->tall;
    Layout_1404AE230(self);
    for (int i = 0; i < self->count; ++i)
        if (self->entries[i].image && i != self->index)
            self->entries[i].image = nullptr;
    auto color = Get(self, "Label.DisabledFgColor1", scheme);
    self->methods->Disabled1(self, color);
    color = Get(self, "Label.DisabledFgColor2", scheme);
    self->methods->Disabled2(self, color);
    color = Get(self, "Label.BgColor", scheme);
    self->methods->Background(self, color);
    switch (self->style)
    {
    case 1: color = Get(self, "Label.TextDullColor", scheme); self->methods->Foreground(self, color); break;
    case 2: color = Get(self, "Label.TextBrightColor", scheme); self->methods->Foreground(self, color); break;
    default: color = Get(self, "Label.TextColor", scheme); self->methods->Foreground(self, color); break;
    }
    self->selected = Get(self, "Label.SelectedTextColor", scheme);
    auto panels = panels_14D40B358;
    panels->methods->Priority(panels, self->methods->Handle(self), ParseInteger_1411ADD80(scheme->methods->Resource(scheme, "Label.CursorPriority")));
}
