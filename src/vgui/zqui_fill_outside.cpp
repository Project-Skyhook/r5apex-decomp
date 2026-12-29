// VGUI: fills the region outside a child rectangle for vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(Panels*, void*, int&, int&);
        void* slots2[6];
        void (*GetPosition)(Panels*, void*, int&, int&);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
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
static FORCEINLINE void Position(Panel* panel, int& x, int& y)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->GetPosition(panels, panel->methods->Handle(panel), x, y);
}
static FORCEINLINE void Fill(int x, int y, int right, int bottom)
{
    g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, x, y, right, bottom);
}
}

// @decomp va=0x1404d3070 symbol=Panel_FillOutside_1404D3070 status=cleaned name=vgui::Panel::FillOutside subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_FillOutside_1404D3070(Panel* self, Color color, int x, int y, int wide, int tall, Panel* child)
{
    int width, height;
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->GetSize(panels, child->methods->Handle(child), width, height);
    int cx, cy;
    Position(child, cx, cy);
    int left = cx;
    int top = cy;
    int px, py;
    Position(self, px, py);
    left -= px;
    top -= py;
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    int right = x + wide;
    int bottom = y + tall;
    int childRight = left + width;
    int childBottom = top + height;
    if (top > y)
    {
        Fill(x, y, right, top);
        y = top;
    }
    if (childBottom < bottom)
    {
        Fill(x, childBottom, right, bottom);
        bottom = childBottom;
    }
    if (left > x)
        Fill(x, y, left, bottom);
    if (childRight < right)
        Fill(childRight, y, right, bottom);
}
