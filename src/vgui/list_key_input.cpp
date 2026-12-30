#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* a[5];
        void (*Repaint)(Panel*);
        void* b[9];
        void (*State)(Panel*, bool);
        void* c[56];
        void (*Invalidate)(Panel*, bool, bool);
    }* methods;
    byte pad[0x320];
    int id;
    byte unused[0x5c];
    byte selected;
};
struct VGui {
    struct Methods {
        void* slots[19];
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
struct PanelSystem {
    struct Methods {
        void* slots[33];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
struct KeySystem {
    struct Methods {
        void* first;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
extern "C" KeySystem keys_141F105C0;
extern "C" void* Init_140472FB0(void*, const char*, const char*, int);

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

struct Entry {
    Panel* row;
    int prev, next;
};
struct VisibleRows {
    int* data;
    s64 capacity, grow;
    int count;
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
        void* a[72];
        void (*Invalidate)(List*, bool, bool);
        void* b[211];
        int (*Selected)(List*);
        void* c[8];
        void (*Select)(List*, int, int);
        void* d[14];
        float (*Rows)(List*);
        int (*Top)(List*);
    }* methods;
    byte pad[0x2e0];
    int columns;
    byte gap[12];
    Entry* rows;
    unsigned limit;
    byte reserved[32];
    int last;
    byte space[8];
    VisibleRows visible;
    byte spare[0x30];
    int column;
    byte flags;
    byte unused[35];
    int selectedCount;
    int anchor;
    int selected;
    byte tail[0x54];
    s64 edit;
    FORCEINLINE bool Valid(int id)
    {
        return unsigned(id) < limit && id <= last && (rows[id].prev != id || rows[id].next == id);
    }
};
extern "C" void Base_1404C76A0(List*, int);
extern "C" void Forward_1404C4FB0(List*, void*);

}

// @decomp va=0x1404b4230 symbol=List_Key_1404B4230 status=cleaned name=vgui::ListPanel::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void List_Key_1404B4230(List* self, int code)
{
    if (Resolve(self->edit))
    {
        auto memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 0x50);
        auto message = memory ? Init_140472FB0(memory, "KeyCodeTyped", "code", code) : nullptr;
        Forward_1404C4FB0(self, message);
        return;
    }
    int columns = self->columns;
    int count = self->visible.count;
    if (!count)
    {
        Base_1404C76A0(self, code);
        return;
    }
    int top = self->methods->Top(self);
    unsigned pageBits;
    _addcarry_u32(0, int(self->methods->Rows(self)), 0, &pageBits);
    int page = static_cast<int>(pageBits);
    int index = 0;
    if (self->Valid(self->selected))
        index = self->visible.Find(self->selected);
    int column = self->column;
    switch (code)
    {
    case 74: index = 0; break;
    case 75: index = count - 1; break;
    case 76:
        if (index <= top)
            index += 1 - page;
        else
            index = top;
        break;
    case 77:
        if (index >= top - 1 + page)
            index = index - 1 + page;
        else
            index = top - 1 + page;
        break;
    case 88: --index; break;
    case 90: ++index; break;
    case 89:
        if (!(self->flags & 8))
            goto base;
        if (self->methods->Selected(self) == 1 && column >= 0)
        {
            column = column - 1 < 0 ? 0 : column - 1;
            break;
        }
        // Fall through to the right arrow handler.
    case 91:
        if (!(self->flags & 8) || self->methods->Selected(self) != 1 || column < 0)
            goto base;
        if (++column >= columns)
            column = columns - 1;
        break;
    default:
    base:
        Base_1404C76A0(self, code);
        return;
    }
    index = index > count - 1 ? count - 1 : (index < 0 ? 0 : index);
    int id = self->visible.data[index];
    if (id != self->selected || column != self->column || self->selectedCount > 1)
        self->methods->Select(self, id, column);
    self->methods->Invalidate(self, false, false);
}
