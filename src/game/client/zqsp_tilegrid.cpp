#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x780 - 0x138];
        int (*GetValue)(Panel*);
        void (*SetRange)(Panel*, int, int);
        byte pad790[0x798 - 0x790];
        void (*SetWindow)(Panel*, int);
    }* methods;
    byte pad[0x2d8 - 8];
    Panel** items;
    byte gap[0x10];
    int count;
    Panel* viewport;
    Panel* scroll;
    byte reserve[0x10];
    int spacing;
    byte other[8];
    int itemWidth, itemHeight, columns;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE int Height() { int w, h; GetSize(w, h); return h; }
    FORCEINLINE void Show(bool visible) { methods->SetVisible(this, visible); }
    FORCEINLINE int Value() { return methods->GetValue(this); }
    FORCEINLINE bool IsVisible(int index)
    {
        int height = viewport->Height();
        int row = index / columns;
        int extent = itemHeight;
        int top = row * extent + (row - 1) * spacing;
        // Keep the row height in a separate temporary across the scrollbar query.
        unsigned saved;
        _addcarry_u32(0, extent, 0, &saved);
        int value = scroll->Value();
        return top < value + height && int(saved) + top > value;
    }
};
}

// @decomp va=0x1409301a0 symbol=LayoutGrid_1409301A0 status=cleaned name=LayoutGrid subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutGrid_1409301A0(Panel* self)
{
    int count = self->count;
    int rows = (count - 1 + self->columns) / self->columns;
    int offset = self->scroll->Value();
    int total = (self->spacing + self->itemHeight) * rows;
    int window = self->viewport->Height() + self->spacing;
    self->scroll->methods->SetRange(self->scroll, 0, total);
    self->scroll->methods->SetWindow(self->scroll, window);
    self->scroll->Show(total > window);
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < self->columns; ++col)
        {
            int index = self->columns * row + col;
            if (index >= count)
                continue;
            if (self->IsVisible(index))
            {
                self->items[index]->SetSize(self->itemWidth, self->itemHeight);
                self->items[index]->SetPos((self->itemWidth + self->spacing) * col,
                                           (self->itemHeight + self->spacing) * row - offset);
                self->items[index]->Show(true);
            }
            else
            {
                self->items[index]->SetSize(1, 1);
                self->items[index]->SetPos(-10, -10);
                self->items[index]->Show(false);
            }
        }
    }
}
