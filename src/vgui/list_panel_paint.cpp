#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace ListRun
{
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[4];
        void (*Repaint)(Panel*);
        void* gap[3];
        void (*Clip)(Panel*, int&, int&, int&, int&);
        void* gap2[28];
        void (*Show)(Panel*, bool);
        bool (*Visible)(Panel*);
        void* gap3[7];
        void* (*Parent)(Panel*);
        void (*SetParent)(Panel*, void*);
        void* gap4[191];
        int (*Value)(Panel*);
    }* methods;
};
struct Column
{
    Panel* header;
    byte pad[0x70];
};
struct Image
{
    struct Table
    {
        void (*Paint)(Image*);
        void (*Position)(Image*, int, int);
        void* pad[2];
        void (*Size)(Image*, int, int);
    }* methods;
};
struct List
{
    struct Table
    {
        void* (*Handle)(List*);
        void* pad[252];
        void (*Sort)(List*);
        void* gap[48];
        Panel* (*Cell)(List*, int, int);
        void* gap2[5];
        float (*Rows)(List*);
    }* methods;
    byte pad[0x280];
    Column* columns;
    byte gap[0x40];
    byte* order;
    size_t capacity, grow;
    int columnCount;
    byte gap2[0x44];
    int* items;
    size_t itemCapacity, itemGrow;
    int count;
    byte gap3[0x1c];
    Panel* cell;
    byte gap4[8];
    Panel* scroll;
    int unused;
    byte flags;
    int headerHeight, rowHeight;
    byte gap5[0x44];
    int x, y;
    byte gap6[0x24];
    Image* empty;
};
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*Position)(Panels*, void*, int, int);
        void* gap[8];
        void (*Resize)(Panels*, void*, int, int);
        void (*Size)(Panels*, void*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[112];
        void (*Push)(Surface*, void*, bool);
        void (*Pop)(Surface*, void*);
    }* methods;
};
extern "C" Panels* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
template<class T>
static FORCEINLINE void Size(T* self, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->Size(panels, self->methods->Handle(self), w, h);
}

// @decomp va=0x1404B32B0 symbol=List_Paint_1404B32B0 status=cleaned name=vgui::ListPanel::Paint subsys=vgui_and_input
extern "C" void List_Paint_1404B32B0(List* self)
{
    if (self->flags & 1)
        self->methods->Sort(self);
    int w, h;
    Size(self, w, h);
    self->y = self->headerHeight + 1;
    self->x = 0;
    int count = self->count;
    int start = 0;
    if (int(self->methods->Rows(self)) <= count)
        start = self->scroll->methods->Value(self->scroll);
    int scrollWidth;
    if (self->scroll->methods->Visible(self->scroll))
    {
        int sw, sh;
        Size(self->scroll, sw, sh);
        scrollWidth = sw;
    }
    else
        scrollWidth = 0;
    int right = w - scrollWidth - 8;
    int row = 0;
    bool stop = false;
    for (int i = start; i < count; ++i)
    {
        if (stop)
            break;
        int x = 0;
        if (i < 0 || i >= self->count)
            continue;
        int item = self->items[i];
        for (int j = 0; j < self->columnCount; ++j)
        {
            auto header = self->columns[self->order[j]].header;
            auto cell = self->methods->Cell(self, item, j);
            if (!header->methods->Visible(header))
                continue;
            int cw, ch;
            Size(header, cw, ch);
            if (cell)
            {
                auto parent = self->methods->Handle(self);
                if (cell->methods->Parent(cell) != parent)
                    cell->methods->SetParent(cell, self->methods->Handle(self));
                if (!cell->methods->Visible(cell))
                    cell->methods->Show(cell, true);
                int top = row * self->rowHeight + self->y;
                if (self->rowHeight + top >= h)
                {
                    stop = true;
                    break;
                }
                int left = x + self->x + 2;
                union { Panels* panels; u64 panelAddress; };
                panels = panels_14D40B358;
                panels->methods->Position(panels, cell->methods->Handle(cell), left, top);
                panels = panels_14D40B358;
                auto resizeCell = PointerOps::ThroughCarry(cell);
                _ReadWriteBarrier();
                int end = cw + left < right ? cw + left : right;
                int height = self->rowHeight;
                int width = IndexOps::ThroughCarry(end - left);
                auto methods = panels->methods;
                auto handle = resizeCell->methods->Handle(resizeCell);
                methods->Resize(panels, handle, width, height - 1);
                cell->methods->Repaint(cell);
                auto surface = surface_14D40B3B0;
                surface->methods->Push(surface, cell->methods->Handle(cell), false);
                int l,t,r,b;
                cell->methods->Clip(cell, l, t, r, b);
                if (b - t < self->rowHeight - 3)
                {
                    stop = true;
                    break;
                }
                surface = surface_14D40B3B0;
                surface->methods->Pop(surface, cell->methods->Handle(cell));
            }
            x += cw;
        }
        ++row;
    }
    self->cell->methods->Show(self->cell, false);
    if (self->count < 1 && self->empty)
    {
        self->empty->methods->Position(self->empty, self->x + 8, self->y + 4);
        self->empty->methods->Size(self->empty, w - 8, self->rowHeight);
        self->empty->methods->Paint(self->empty);
    }
}

}
