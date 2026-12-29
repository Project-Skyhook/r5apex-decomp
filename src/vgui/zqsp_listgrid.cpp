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
struct Panel;
struct Node
{
    Panel* item;
    int previous, next;
};
struct Order
{
    int* ids;
    s64 capacity, growth;
    int count;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x1f0 - 0x138];
        void (*Focus)(Panel*, bool);
        byte pad1F8[0x240 - 0x1f8];
        void (*Invalidate)(Panel*, bool, bool);
        byte pad248[0x780 - 0x248];
        int (*Value)(Panel*);
        void (*SetRange)(Panel*, int, int);
        byte pad790[0x798 - 0x790];
        void (*SetRangeWindow)(Panel*, int);
        byte pad7A0[0x7d0 - 0x7a0];
        void (*Sort)(Panel*);
        void (*SetStep)(Panel*, int);
        byte pad7E0[0x818 - 0x7e0];
        int (*Rows)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* scroll;
    Node* nodes;
    byte pad2[0x2ac - 0x290];
    int count;
    byte extra[16];
    Order order;
    byte reserved[8];
    int rowHeight;
    byte rest[0x318 - 0x2ec];
    int selection;
    int index;
    bool dirty;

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
    FORCEINLINE int Height()
    {
        int w, h;
        GetSize(w, h);
        return h;
    }
    FORCEINLINE Panel* Item(int i)
    {
        return nodes[order.ids[i]].item;
    }
    FORCEINLINE void Show(bool visible)
    {
        methods->SetVisible(this, visible);
    }
};
extern "C" int ColumnWidth_1404B9360(Panel*);
}

// @decomp va=0x1404b93f0 symbol=LayoutList_1404B93F0 status=cleaned name=ListViewPanel::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutList_1404B93F0(Panel* self)
{
    if (self->dirty)
        self->methods->Sort(self);
    if (!self->count)
        return;
    int w, h;
    self->GetSize(w, h);
    int width = ColumnWidth_1404B9360(self);
    if (width < 24)
        width = 24;
    int columns = w / width;
    self->scroll->Show(false);
    int rows = self->methods->Rows(self);
    if (rows < 1)
        rows = 1;
    int first = 0;
    int count = self->methods->Value(self);
    auto* scroll = self->scroll;
    auto* methods = reinterpret_cast<Panel::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(scroll->methods))));
    int span = (count + rows - 1) / rows;
    if (span > columns)
    {
        methods->SetVisible(scroll, true);
        rows = self->methods->Rows(self);
        int total = (self->methods->Value(self) + rows - 1) / (rows > 0 ? rows : 1);
        self->scroll->methods->Focus(self->scroll, false);
        self->scroll->methods->SetRangeWindow(self->scroll, columns);
        self->scroll->methods->SetRange(self->scroll, 0, total);
        self->scroll->methods->SetStep(self->scroll, 1);
        int w1, h1, w2, h2;
        self->scroll->GetSize(w1, h1);
        self->scroll->SetPos(0, h - h1 - 2);
        self->scroll->GetSize(w2, h2);
        self->scroll->SetSize(w - 4, h2);
        self->scroll->methods->Invalidate(self->scroll, false, false);
        first = self->scroll->methods->Value(self->scroll) * rows;
    }
    else
        methods->SetVisible(scroll, false);

    int row = 0, x = 0, y = 0;
    int last = first + (columns + 1) * rows - 1;
    for (int i = 0; i < self->order.count; ++i)
    {
        if (i >= first && i <= last)
        {
            self->Item(i)->Show(true);
            self->Item(i)->SetPos(x, y);
            int next = row + 1;
            if (next == rows)
            {
                x += width;
                y = 0;
            }
            else
                y += self->rowHeight;
            row = next != rows ? next : 0;
        }
        else
            self->Item(i)->Show(false);
    }
}
