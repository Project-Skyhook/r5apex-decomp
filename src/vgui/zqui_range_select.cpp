#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Row {
    struct Methods {
        void* a[5];
        void (*Repaint)(Row*);
        void* b[9];
        void (*State)(Row*, bool);
        void* c[56];
        void (*Invalidate)(Row*, bool, bool);
    }* methods;
    byte pad[0x340];
    byte selected;
};
struct Entry {
    Row* row;
    int prev, next;
};
struct Vector;
extern "C" void Grow_1401E9C50(Vector*, s64);
struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Append(const int& id)
    {
        int index = count;
        s64 extra = (index + 1) - capacity;
        if (extra > 0)
            Grow_1401E9C50(this, extra);
        ++count;
        data[index] = id;
    }
    FORCEINLINE int Find(int id)
    {
        int size = count;
        for (int i = 0; i < size; ++i)
            if (data[i] == id)
                return i;
        return -1;
    }
};
struct List {
    struct Methods {
        void* slots[255];
        void (*Clear)(List*);
    }* methods;
    byte pad[0x280];
    Entry* rows;
    unsigned limit;
    byte reserved[12];
    int first;
    byte gap[16];
    int last;
    byte spare[8];
    Vector visible;
    byte space[0x18];
    Vector selection;
    int current, anchor;
    FORCEINLINE bool Valid(int id)
    {
        return unsigned(id) < limit && id <= last && (rows[id].prev != id || rows[id].next == id);
    }
};
struct Input {
    struct Methods {
        void* slots[18];
        bool (*Down)(Input*, int);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" void Update_1404B7C00(Row*);
}

// @decomp va=0x1404b9950 symbol=List_Select_1404B9950 status=cleaned name=vgui::ListPanel::SelectRange subsys=vgui_and_input
extern "C" void List_Select_1404B9950(List* self, int id)
{
    if (!self->Valid(self->anchor))
        self->anchor = self->first;
    _ReadWriteBarrier();
    int start = -1, end = -1;
    for (int i = 0; i < self->visible.count; ++i)
    {
        int item = self->visible.data[i];
        if (item == id)
        {
            start = i;
            end = self->visible.Find(self->anchor);
            break;
        }
        if (item == self->anchor)
        {
            start = self->visible.Find(self->anchor);
            end = i;
            break;
        }
    }
    if (!input_14D40B3B8->methods->Down(input_14D40B3B8, 83) && !input_14D40B3B8->methods->Down(input_14D40B3B8, 84))
        self->methods->Clear(self);
    for (int i = start; i <= end; ++i)
    {
        auto row = self->rows[self->visible.data[i]].row;
        if (row->selected != 1)
        {
            row->selected = true;
            row->methods->State(row, false);
            Update_1404B7C00(row);
            row->methods->Invalidate(row, false, false);
            row->methods->Repaint(row);
        }
        self->selection.Append(self->visible.data[i]);
        self->current = id;
    }
}
