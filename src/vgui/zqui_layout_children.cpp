#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
    }* methods;
    byte pad[0xe4];
    short left, top, right, bottom;
    byte pad2[6];
    byte corner;
    byte pad3[5];
    byte resize;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[20];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" void BaseLayout_1404C91E0(Panel*);
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE void GetSize(Panel* panel, int& wide, int& tall)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), wide, tall);
}
static FORCEINLINE void GetPos(Panel* panel, int& x, int& y)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
}
}

// @decomp va=0x14049ebc0 symbol=Layout_14049EBC0 status=cleaned name=vgui::EditablePanel::PerformLayout subsys=vgui_and_input
extern "C" void Layout_14049EBC0(Panel* self)
{
    BaseLayout_1404C91E0(self);
    int wide, tall;
    GetSize(self, wide, tall);
    for (int i = 0; i < Count(self); ++i)
    {
        Panel* child = Child(self, i);
        if (!child)
            continue;
        int corner = child->corner & 15;
        int resize = child->resize & 15;
        if (corner == 10 && !resize)
            continue;
        int x, y, w, h;
        GetPos(child, x, y);
        GetSize(child, w, h);
        int left = child->left, top = child->top, right = child->right, bottom = child->bottom;
        bool resizeX = resize == 1 || resize == 3;
        bool resizeY = resize == 2 || resize == 3;
        int x2, y2;
        if (corner == 1 || corner == 3)
        {
            x2 = wide + left;
            x = resizeX ? right : x2 - w;
        }
        else
        {
            x = left;
            x2 = resizeX ? wide + right : x + w;
        }
        if (corner == 2 || corner == 3)
        {
            y2 = tall + top;
            y = resizeY ? bottom : y2 - h;
        }
        else
        {
            y = top;
            y2 = resizeY ? tall + bottom : y + h;
        }
        if (x2 < x)
            x2 = x;
        if (y2 < y)
            y2 = y;
        SetBounds_1404C3930(child, x, y, x2 - x, y2 - y);
    }
}
