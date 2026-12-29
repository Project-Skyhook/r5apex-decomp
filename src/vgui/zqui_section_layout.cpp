// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Item;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[37];
        void (*Show)(Panel*, bool);
        bool (*Visible)(Panel*);
        void* gap[200];
        int (*Value)(Panel*);
        void* gap2[14];
        int (*Font)(Panel*);
    }* methods;
};
struct Section
{
    int id;
    bool always;
    Panel* header;
    byte pad[40];
};
struct Menu
{
    struct Table
    {
        void* (*Handle)(Menu*);
        void* pad[257];
        int (*Count)(Menu*, int);
        void* gap[3];
        int (*Width)(Menu*, int, int);
    }* methods;
    byte pad[0x274];
    int spacing;
    byte gap[0x18];
    Section* sections;
    s64 capacity, growth;
    int count;
    byte gap2[0x74];
    Item** items;
    s64 itemCapacity, itemGrowth;
    int itemCount;
    s64 edit;
    int editRow, editColumn;
    int unused, rowHeight;
    Panel* scroll;
    byte gap3[12];
    bool headers;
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
    int row, id;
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
        x = 0;
        width = 0;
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
struct KeyValues;
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*Position)(Panels*, void*, int, int);
        void* gap[8];
        void (*Resize)(Panels*, void*, int, int);
        void (*Size)(Panels*, void*, int&, int&);
        void* gap2[65];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[88];
        int (*Height)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
struct VGui
{
    struct Table
    {
        void* pad[19];
        void* (*Handle)(VGui*, s64);
        void* gap[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Panels* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = vgui_14D40B3C0->methods->Handle(vgui_14D40B3C0, id);
        if (handle)
            return panels_14D40B358->methods->Resolve(panels_14D40B358, handle, module_167F4FAF0);
    }
    return nullptr;
}


template<class T>
static FORCEINLINE void Place(T* panel, int x, int y, int width, int height)
{
    auto panels = panels_14D40B358;
    panels->methods->Position(panels, panel->methods->Handle(panel), x, y);
    panels = panels_14D40B358;
    panels->methods->Resize(panels, panel->methods->Handle(panel), width, height);
}
}

// @decomp va=0x1404E8B50 symbol=Section_Layout_1404E8B50 status=cleaned name=vgui::SectionedListPanel::LayoutPanels subsys=vgui_and_input
extern "C" void Section_Layout_1404E8B50(Menu* self, int& total)
{
    int font = 0;
    if (self->count)
    {
        auto header = self->sections->header;
        font = header->methods->Font(header);
    }
    int headerHeight = font ? surface_14D40B3B0->methods->Height(surface_14D40B3B0, font) + 7 : 20;
    int width;
    {
        int w, h;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, self->methods->Handle(self), w, h);
        width = w - 10;
    }
    int y = 5;
    if (self->scroll->methods->Visible(self->scroll))
    {
        y -= self->scroll->methods->Value(self->scroll);
        auto scroll = self->scroll;
        int sw, sh;
        auto panels = panels_14D40B358;
        panels->methods->Size(panels, scroll->methods->Handle(scroll), sw, sh);
        width -= sw;
    }
    for (int n = 0; n < self->count; ++n)
    {
        auto& section = self->sections[n];
        int first = -1, last = -1;
        for (int i = 0; i < self->itemCount; ++i)
        {
            if (self->items[i]->id == section.id)
            {
                if (first == -1)
                    first = i;
                last = i;
            }
        }
        if (first == -1 && !section.always)
        {
            auto header = section.header;
            header->methods->Show(header, false);
            continue;
        }
        if (self->headers)
        {
            Place(section.header, 5, y, width, headerHeight);
            section.header->methods->Show(section.header, true);
            y += headerHeight;
        }
        else
            section.header->methods->Show(section.header, false);
        if (first != -1 || !section.always)
        {
            for (int i = first; i <= last; ++i)
            {
                auto item = self->items[i];
                Place(item, 5, y, width, self->rowHeight);
                if (Resolve(self->edit) && self->editRow == item->row)
                {
                    int offset, span;
                    item->Bounds(self->editColumn, offset, span);
                    Place(Resolve(self->edit), self->spacing + offset, y, span, self->rowHeight);
                }
                y += self->rowHeight + self->spacing;
            }
        }
        y += 8;
    }
    total = y;
    if (self->scroll->methods->Visible(self->scroll))
        total += self->scroll->methods->Value(self->scroll);
}
