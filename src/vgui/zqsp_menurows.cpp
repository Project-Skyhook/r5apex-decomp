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
        bool (*IsVisible)(Panel*);
        byte pad140[0x780 - 0x140];
        int (*Value)(Panel*);
    }* methods;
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
};
struct Node
{
    Panel* item;
    int prev, next;
};
template<typename T>
struct Vector
{
    T* entries;
    s64 capacity, growth;
    int count;
};
struct Menu
{
    byte panel[0x280];
    int rowHeight;
    byte reserved[12];
    Panel* scroll;
    Node* nodes;
    s64 capacity, growth;
    int head;
    byte gap[0x2d0 - 0x2b4];
    Vector<int> visible;
    Vector<int> order;
    Vector<int> separators;
    Vector<Panel*> lines;
};
extern "C" void Grow_1401E9C50(Vector<int>*, s64);

static FORCEINLINE int Find(Vector<int>& list, int key)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == key)
            return i;
    return -1;
}
static FORCEINLINE void Append(Vector<int>& list, int id)
{
    int index = list.count;
    s64 extra = index + 1 - list.capacity;
    if (extra > 0)
        Grow_1401E9C50(&list, extra);
    ++list.count;
    list.entries[index] = id;
}
}

// @decomp va=0x14050ea60 symbol=SelectMenuRows_14050EA60 status=cleaned name=Menu::SelectMenuRows subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SelectMenuRows_14050EA60(Menu* self, int maxItems, int height)
{
    for (int id = self->head; id != -1; id = self->nodes[id].next)
    {
        auto* item = self->nodes[id].item;
        item->SetPos(0, 0);
        item->SetSize(0, 0);
    }
    for (int i = 0; i < self->lines.count; ++i)
    {
        auto* line = self->lines.entries[i];
        line->methods->SetVisible(line, false);
    }

    self->visible.count = 0;
    int total = 0;
    _ReadWriteBarrier();
    int first = self->scroll->methods->Value(self->scroll);
    if (first >= self->order.count)
        return;
    s64 offset = first;
    for (int i = first; i < self->order.count; ++i, ++offset)
    {
        auto* entries = *static_cast<int* volatile*>(&self->order.entries);
        auto* nodes = self->nodes;

        int id = entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset))];
        u64 node;
        _addcarry_u64(0, static_cast<s64>(id), 0, &node);
        auto* item = nodes[node].item;
        if (!item->methods->IsVisible(item))
            continue;
        int rowHeight = self->rowHeight;
        if (Find(self->separators, id) != -1)
            rowHeight += 3;
        total += rowHeight;
        if (total > height || (maxItems > 0 && self->visible.count >= maxItems))
            break;
        Append(self->visible, id);
    }
}
