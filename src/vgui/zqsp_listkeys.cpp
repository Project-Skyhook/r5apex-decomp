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
    int w, h;
    int index;
    bool dirty;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" int ColumnWidth_1404B9360(Panel*);
extern "C" void Select_1404B9E30(Panel*, int);
extern "C" void BaseKey_1404C76A0(Panel*, int);

static DECOMP_NOINLINE int Find_140222930(const Order* list, const int* value)
{
    int count = list->count;
    for (int i = 0; i < count; ++i)
        if (list->ids[i] == *value)
            return i;
    return -1;
}

static FORCEINLINE int Page(Panel* self, int& w, int& h)
{
    self->GetSize(w, h);
    int columnWidth = ColumnWidth_1404B9360(self);
    if (!columnWidth)
        columnWidth = w;
    int columns = w / columnWidth;
    return self->methods->Rows(self) * columns;
}
}

// @decomp va=0x1404b9f00 symbol=ListKey_1404B9F00 status=cleaned name=ListViewPanel::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListKey_1404B9F00(Panel* self, int key)
{
    int count = self->count;
    if (!count)
        return;
    int w, h;
    int index;
    switch (key)
    {
    case 74:
        if (self->order.count > 0)
        {
            Select_1404B9E30(self, self->order.ids[0]);
        }
        return;
    case 75:
        if (count > 0)
        {
            Select_1404B9E30(self, self->order.ids[self->order.count - 1]);
        }
        return;
    case 88:
        index = Find_140222930(&self->order, &self->selection) - 1;
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 90:
        index = Find_140222930(&self->order, &self->selection) + 1;
        if (index >= count)
            index = count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 89:
        index = Find_140222930(&self->order, &self->selection) - self->methods->Rows(self);
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 91:
        index = Find_140222930(&self->order, &self->selection);
        index = self->methods->Rows(self) + index;
        if (index >= self->order.count)
            index = self->order.count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    case 76:
    {
        int page = Page(self, w, h);
        index = Find_140222930(&self->order, &self->selection) - page;
        if (index < 0)
            index = 0;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    }
    case 77:
    {
        int page = Page(self, w, h);
        index = Find_140222930(&self->order, &self->selection) + page;
        if (index >= self->order.count)
            index = self->order.count - 1;
        Select_1404B9E30(self, self->order.ids[index]);
        return;
    }
    default:
        BaseKey_1404C76A0(self, key);
        return;
    }
}
