#include "tier0/index_bits.h"
#include "tier0/platform.h"

namespace PanelRun {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[37];
        void (*Show)(Panel*, bool);
        bool (*Visible)(Panel*);
        void* slots40[200];
        int (*Value)(Panel*);
        void (*SetRange)(Panel*, int, int);
        void* slot242;
        void (*SetWindow)(Panel*, int);
        void* slots244[7];
        void (*SetStep)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Entry {
    Panel* item;
    Panel* label;
    void* unused;
};
struct List : Panel {
    byte pad[0x278];
    Entry* entries;
    byte pad2[0x30];
    int* order;
    byte pad3[16];
    int count;
    int reserved;
    Panel* scroll;
    Panel* canvas;
    byte pad4[8];
    int labelWidth;
    int columns;
    int unused;
    int gap;
    bool showScroll;
    bool reserved2;
    bool stretch;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);

static FORCEINLINE void GetSize(Panel* panel, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), w, h);
}
static FORCEINLINE int Wide(Panel* panel)
{
    int w, h;
    GetSize(panel, w, h);
    return w;
}
static FORCEINLINE int Tall(Panel* panel)
{
    int w, h;
    GetSize(panel, w, h);
    return h;
}
static FORCEINLINE void SetPos(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}
static FORCEINLINE void SetSize(Panel* panel, int w, int h)
{
    auto panels = panels_14D40B358;
    panels->methods->SetSize(panels, panel->methods->Handle(panel), w, h);
}
static FORCEINLINE int ContentHeight(List* self)
{
    int visible = 0;
    int rowHeight = 0;
    int total = 0;
    for (int i = 0; i < self->count; ++i)
    {
        auto item = self->entries[self->order[i]].item;
        if (!item || !item->methods->Visible(item))
            continue;
        int column = visible % IndexOps::ThroughSimd(self->columns);
        int h = Tall(item);
        rowHeight = rowHeight < IndexOps::ThroughSimd(h) ? IndexOps::ThroughSimd(h) : rowHeight;
        if (!column)
            total += self->gap;
        if (column >= self->columns - 1)
        {
            total = total + rowHeight;
            rowHeight = 0;
        }
        ++visible;
    }
    return self->gap + total + rowHeight;
}

// @decomp va=0x1404d6e80 symbol=PanelRun_Layout_1404D6E80 status=cleaned name=vgui::PanelListPanel::PerformLayout subsys=vgui_and_input
extern "C" void PanelRun_Layout_1404D6E80(List* self)
{
    int w, h;
    GetSize(self, w, h);
    int height = ContentHeight(self);
    self->scroll->methods->Show(self->scroll, self->showScroll);
    self->scroll->methods->SetRange(self->scroll, 0, height);
    self->scroll->methods->SetWindow(self->scroll, h);
    self->scroll->methods->SetStep(self->scroll, h / 4);
    {
        int scrollWidth, scrollHeight;
        GetSize(self->scroll, scrollWidth, scrollHeight);
        SetPos(self->scroll, w - scrollWidth - 2, 0);
        SetSize(self->scroll, Wide(self->scroll), h - 2);
    }
    int top = self->scroll->methods->Value(self->scroll);
    SetPos(self->canvas, 1, -top);
    SetSize(self->canvas, w - Wide(self->scroll) - 2, height);
    int offset = self->scroll->methods->Value(self->scroll);
    int rowHeight = 0;
    int y = 0;
    int extent = 0;
    int x = self->labelWidth + self->gap;
    int columnWidth = (w - Wide(self->scroll) - x - 12) / self->columns;
    for (int i = 0; i < self->count; ++i)
    {
        auto& entry = self->entries[self->order[i]];
        if (!entry.item || !entry.item->methods->Visible(entry.item))
            continue;
        int column = i % self->columns;
        if (!column)
            y += self->gap;
        if (rowHeight < Tall(entry.item))
            rowHeight = Tall(entry.item);
        if (extent >= offset)
        {
            if (entry.label)
                SetBounds_1404C3930(entry.label, 0, y, self->labelWidth, Tall(entry.item));
            int width = self->stretch ? columnWidth : Wide(entry.item);
            SetBounds_1404C3930(entry.item, x + column * columnWidth, y, width, Tall(entry.item));
        }
        if (column >= self->columns - 1)
        {
            extent += rowHeight;
            y += rowHeight;
            rowHeight = 0;
        }
    }
}

}
