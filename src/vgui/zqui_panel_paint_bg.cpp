// VGUI: paints the background rectangle for vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[38];
        bool (*Visible)(Panel*);
        void* slots2[106];
        void (*Rounded)(Panel*, int, int, int, int, Color, float);
        void (*RoundedBox)(Panel*, int, int, int, int, Color, float, bool, bool);
        void* slots3[2];
        void (*Corners)(Panel*, int, int, int, int, Color, float);
        void* slots4[28];
        void (*PaintAround)(Panel*, Color, int, int, int, int, Panel*);
        int (*Mode)(Panel*);
        void (*Inset)(Panel*, int&, int&);
    }* methods;
    byte pad[0x48];
    s64 skip;
    byte pad2[0x8c];
    Color background;
    byte pad3[0x124];
    int mode;
};
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, Color);
        void* slots2[2];
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panel* ResolveHandle_1404CDEA0(s64*);
struct Panels
{
    struct Methods
    {
        void* slots[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* other[65];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 sibling)
{
    if (sibling != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, sibling);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404c4590 symbol=Panel_PaintBackground_1404C4590 status=cleaned name=vgui::Panel::PaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PaintBackground_1404C4590(Panel* self)
{
    int width, height;
    auto panels = g_Panels_14D40B358;
    auto table = panels->methods;
    table->Size(panels, self->methods->Handle(self), width, height);
    if (Resolve(self->skip))
    {
        auto child = Resolve(self->skip);
        if (child->methods->Visible(child))
        {
            if (self->methods->Mode(self) == 2)
            {
                int x, y;
                self->methods->Inset(self, x, y);
                self->methods->Corners(self, 0, 0, width, height, self->background, 1.f);
                width -= 2 * x;
                height -= 2 * y;
                Color color = self->background;
                auto methods = self->methods;
                methods->PaintAround(self, color, x, y, width, height, ResolveHandle_1404CDEA0(&self->skip));
            }
            else
            {
                Color color = self->background;
                auto methods = self->methods;
                methods->PaintAround(self, color, 0, 0, width, height, ResolveHandle_1404CDEA0(&self->skip));
            }
            return;
        }
    }
    Color bg = self->background;
    switch (self->mode)
    {
    case 1:
        self->methods->Rounded(self, 0, 0, width, height, bg, 1.f);
        break;
    case 2:
        self->methods->RoundedBox(self, 0, 0, width, height, bg, 1.f, false, true);
        break;
    default:
        g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bg);
        g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, 0, 0, width, height);
        break;
    }
}
