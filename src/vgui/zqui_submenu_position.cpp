#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[7];
        void (*Insets)(Panel*, int&, int&, int&, int&);
        void* slots9[29];
        void (*Show)(Panel*, bool);
        void* slots39[8];
        void* (*Parent)(Panel*);
        void* slots48[17];
        void (*Front)(Panel*);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[6];
        void (*Absolute)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[117];
        void (*Workspace)(Surface*, int&, int&, int&, int&);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;

static FORCEINLINE void GetSize(Panel* panel, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), w, h);
}
static FORCEINLINE void GetBounds(Panel* panel, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
    GetSize(panel, w, h);
}
static FORCEINLINE void SetPos(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}
}

static FORCEINLINE void ParentToScreen(Panel* self, int& px, int& py)
{
    int dx, dy;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, self->methods->Parent(self), dx, dy);
    px += dx;
    py += dy;
}

// @decomp va=0x14050e8a0 symbol=Menu_Cascade_14050E8A0 status=cleaned name=vgui::Menu::PositionCascadingMenu subsys=vgui_and_input
extern "C" void Menu_Cascade_14050E8A0(Panel* self)
{
    int pw, ph, px, py;
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, self->methods->Parent(self), pw, ph);
    panels = panels_14D40B358;
    panels->methods->GetPos(panels, self->methods->Parent(self), px, py);
    px += pw;
    py = 0;
    ParentToScreen(self, px, py);
    SetPos(self, px, py);

    int x, y, w, h;
    GetBounds(self, x, y, w, h);
    int sx, sy, sw, sh;
    surface_14D40B3B0->methods->Workspace(surface_14D40B3B0, sx, sy, sw, sh);
    if (x + w > sx + sw)
        x -= w + pw + 2;
    else
        ++x;
    if (y + h > sy + sh)
        y = sy + sh - h - 2;
    else
        --y;
    SetPos(self, x, y);
    self->methods->Front(self);
}
