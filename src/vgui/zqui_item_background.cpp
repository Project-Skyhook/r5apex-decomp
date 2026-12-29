#include "tier0/platform.h"

namespace
{
struct Item;
struct Menu
{
    struct Table
    {
        void* pad[258];
        int (*Count)(Menu*, int);
        void* gap[2];
        int (*Flags)(Menu*, int, int);
        int (*Width)(Menu*, int, int);
        void* gap2[3];
        Item* (*Selected)(Menu*);
        void* gap3[15];
        bool (*Disabled)(Menu*);
    }* methods;
    byte pad[0x274];
    int spacing;
    byte gap[0x100];
    bool columns;
};
struct Image
{
    struct Table
    {
        void* pad[2];
        void (*Size)(Image*, int&, int&);
    }* methods;
};
struct Item
{
    struct Table
    {
        void* (*Handle)(Item*);
        void* pad[46];
        void* (*Parent)(Item*);
        void* gap[22];
        bool (*Focused)(Item*);
        void* gap2[192];
        Image* (*GetImage)(Item*, int);
    }* methods;
    byte pad[0xdc];
    u32 background;
    byte gap[0x238];
    Menu* menu;
    int unused, id;
    byte gap2[0x24];
    u32 focus, normal, selected, inactive;
    byte gap3[0x24];
    bool armed;
    byte gap4[2];
    bool play;
    int last;
    byte mask;

    FORCEINLINE void Bounds(int column, int& x, int& width)
    {
        width = 0;
        x = 0;
        int spacing = menu->spacing;
        int count = menu->methods->Count(menu, id);
        for (int i = 0; i < count; ++i)
        {
            int fixed = menu->methods->Width(menu, id, i);
            auto image = methods->GetImage(this, i);
            if (image)
            {
                int w, h;
                image->methods->Size(image, w, h);
                if (fixed >= 0)
                    w = fixed;
                if (i == column)
                {
                    width = w;
                    break;
                }
                x += w + spacing;
            }
        }
    }
};
struct Panels
{
    struct Table
    {
        void* pad[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* gap[29];
        bool (*Child)(Panels*, void*, void*);
    }* methods;
};
struct Input
{
    struct Table
    {
        void* pad[4];
        void* (*Focus)(Input*);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[13];
        void (*Color)(Surface*, u32);
        void* gap[2];
        void (*Fill)(Surface*, int, int, int, int);
        void* gap2[86];
        void (*Sound)(Surface*, const char*);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
extern "C" int Current_1404E7BC0(Item*);
}

// @decomp va=0x1404E74A0 symbol=Item_Background_1404E74A0 status=cleaned name=vgui::MenuItem::PaintBackground subsys=vgui_and_input
extern "C" void Item_Background_1404E74A0(Item* self)
{
    int width, height;
    auto panels = panels_14D40B358;
    panels->methods->Size(panels, self->methods->Handle(self), width, height);
    if (self->menu->columns)
    {
        int count = self->menu->methods->Count(self->menu, self->id);
        bool active = false;
        for (int i = 0; i < count; ++i)
        {
            int x, w;
            self->Bounds(i, x, w);
            if (self->menu->methods->Flags(self->menu, self->id, i) & 64)
                continue;
            u32 color;
            if (Current_1404E7BC0(self) == i && !self->menu->methods->Disabled(self->menu))
            {
                active = true;
                if (i >= 0 && self->play && (self->mask & 1u << (i & 31)) && self->last != i)
                    surface_14D40B3B0->methods->Sound(surface_14D40B3B0, "UI_Menu_Focus");
                color = self->selected;
                self->last = i;
            }
            else
                color = self->inactive;
            surface_14D40B3B0->methods->Color(surface_14D40B3B0, color);
            surface_14D40B3B0->methods->Fill(surface_14D40B3B0, x, 0, x + w, height);
        }
        if (!active)
            self->last = -1;
    }
    else
    {
        u32 color;
        if (self->armed && !self->menu->methods->Disabled(self->menu))
        {
            auto focus = input_14D40B3B8->methods->Focus(input_14D40B3B8);
            bool selected = self->methods->Focused(self);
            if (!selected && focus)
            {
                auto panels = panels_14D40B358;
                selected = panels->methods->Child(panels, focus, self->methods->Parent(self));
            }
            color = selected ? self->focus : self->normal;
        }
        else if (self->menu->methods->Selected(self->menu) == self && !self->menu->methods->Disabled(self->menu))
            color = self->selected;
        else
            color = self->background;
        surface_14D40B3B0->methods->Color(surface_14D40B3B0, color);
        surface_14D40B3B0->methods->Fill(surface_14D40B3B0, 0, 0, width, height);
    }
}
