#include <intrin.h>
#include <string.h>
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
struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Remove(int id)
    {
        int index = -1;
        for (int i = 0; i < count; ++i)
        {
            if (data[i] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            int n = count;
            s64 move = n - index - 1;
            if (move > 0)
            {
                memmove(&data[index], &data[index + 1], move * sizeof(int));
                n = count;
            }
            count = n - 1;
        }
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
        void* slots[56];
        void (*Post)(List*, void*);
        void* tail[198];
        void (*Clear)(List*);
        void (*Select)(List*, int);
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
    FORCEINLINE int Find(Row* row)
    {
        for (int i = first; i != -1; i = rows[i].next)
            if (rows[i].row == row)
                return i;
        return -1;
    }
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

struct KeySystem {
    struct Methods {
        void* first;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" void* Init_140472FB0(void*, const char*, const char*, int);
extern "C" void List_Select_1404B9950(List*, int);

// @decomp va=0x1404b9b50 symbol=List_Mouse_1404B9B50 status=cleaned name=vgui::ListPanel::OnItemPressed subsys=vgui_and_input
extern "C" void List_Mouse_1404B9B50(List* self, Row* row, int code)
{
    int id = self->Find(row);
    if (!self->Valid(id))
        return;
    if (code == 109)
    {
        if (self->selection.Find(id) == -1)
        {
            self->methods->Clear(self);
            self->methods->Select(self, id);
        }
        auto memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 0x50);
        auto message = memory ? Init_140472FB0(memory, "OpenContextMenu", "itemID", id) : nullptr;
        self->methods->Post(self, message);
    }
    else if (input_14D40B3B8->methods->Down(input_14D40B3B8, 79) || input_14D40B3B8->methods->Down(input_14D40B3B8, 80))
        List_Select_1404B9950(self, id);
    else if (input_14D40B3B8->methods->Down(input_14D40B3B8, 83) || input_14D40B3B8->methods->Down(input_14D40B3B8, 84))
    {
        if (self->selection.Find(id) == -1)
            self->methods->Select(self, id);
        else
        {
            self->selection.Remove(id);
            if (row->selected)
            {
                row->selected = false;
                Update_1404B7C00(row);
                row->methods->Invalidate(row, false, false);
                row->methods->Repaint(row);
            }
            self->anchor = id;
            self->current = id;
            auto current = self->rows[id].row;
            current->methods->State(current, false);
        }
    }
    else
    {
        self->methods->Clear(self);
        self->methods->Select(self, id);
    }
}
