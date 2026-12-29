#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct ScrollBar {
    struct Methods {
        void* slots[39];
        bool (*Visible)(ScrollBar*);
        void* a[199];
        void (*Set)(ScrollBar*, int);
        int (*Value)(ScrollBar*);
    }* methods;
};
struct Item {
    struct Methods {
        void* slots[39];
        bool (*Enabled)(Item*);
        void* a[199];
        void (*Text)(Item*, wchar_t*, int);
    }* methods;
};
struct Entry {
    Item* item;
    int prev, next;
};
struct Menu {
    struct Methods {
        void* slots[72];
        void (*Invalidate)(Menu*, bool, bool);
    }* methods;
    byte pad[0x284];
    int rows;
    ScrollBar* bar;
    Entry* items;
    byte pad2[0x1c];
    int count;
    byte pad3[0x30];
    int* order;
    byte pad4[16];
    int visible;
    byte pad5[0x4c];
    int active;
    FORCEINLINE int Find(int id, int size)
    {
        int n = size;
        for (int i = 0; i < n; ++i)
            if (order[i] == id)
                return i;
        return -1;
    }
    FORCEINLINE Item* Current() { return items[active].item; }
    FORCEINLINE bool Outside(int index)
    {
        return index > bar->methods->Value(bar) + (rows - 1) || index < bar->methods->Value(bar);
    }
};
extern "C" void Activate_140510D30(Menu*, int);
}

// @decomp va=0x140511160 symbol=Menu_Navigate_140511160 status=cleaned name=vgui::Menu::MoveSelection subsys=vgui_and_input
extern "C" void Menu_Navigate_140511160(Menu* self, int direction, int depth)
{
    if (self->count <= 0)
        return;
    int size = self->visible;
    int active = self->active;
    _ReadBarrier();
    int index = self->Find(active, size);
    _ReadWriteBarrier();
    index += direction;
    if (index > self->visible - 1)
        index = self->bar->methods->Visible(self->bar) ? self->visible - 1 : 0;
    else if (index < 0)
        index = self->bar->methods->Visible(self->bar) ? self->bar->methods->Value(self->bar) : self->visible - 1;
    if (self->bar->methods->Visible(self->bar))
    {
        int bottom = self->bar->methods->Value(self->bar) + (self->rows - 1);
        auto bar = self->bar;
        auto methods = reinterpret_cast<ScrollBar::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)bar->methods)));
        if (index > bottom || index < methods->Value(bar))
        {
            int value = self->bar->methods->Value(self->bar) + direction;
            self->bar->methods->Set(self->bar, value);
            self->methods->Invalidate(self, false, false);
        }
        if (self->Outside(index))
            self->bar->methods->Set(self->bar, index);
    }
    if (index >= 0 && index < self->visible)
        Activate_140510D30(self, self->order[index]);
    if (depth < self->count)
    {
        wchar_t text[256];
        self->Current()->methods->Text(self->Current(), text, 255);
        if (!text[0] || !self->Current()->methods->Enabled(self->Current()))
            Menu_Navigate_140511160(self, direction, depth + 1);
    }
}
