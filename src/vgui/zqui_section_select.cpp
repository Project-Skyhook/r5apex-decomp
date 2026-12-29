#include <string.h>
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
}
static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}

struct List {
    struct Methods {
        void* a[5];
        void (*Repaint)(List*);
        void* b[50];
        void (*Post)(List*, void*);
    }* methods;
    byte pad[0x280];
    s64 selected;
};
extern "C" void Assign_1404CDEF0(s64*, Panel*);

// @decomp va=0x1404eb0a0 symbol=Section_Select_1404EB0A0 status=cleaned name=vgui::SectionedListPanel::SetSelectedItem subsys=vgui_and_input
extern "C" void Section_Select_1404EB0A0(List* self, Panel* row)
{
    auto& target = self->selected;
    if (Resolve(target) == row)
        return;
    if (Resolve(target))
    {
        auto panel = Resolve(target);
        if (panel->selected)
        {
            panel->selected = 0;
            panel->methods->Invalidate(panel, false, false);
            panel->methods->Repaint(panel);
        }
    }
    Assign_1404CDEF0(&target, row);
    if (Resolve(target))
    {
        auto panel = Resolve(target);
        if (panel->selected != 1)
        {
            panel->methods->State(panel, false);
            panel->selected = 1;
            panel->methods->Invalidate(panel, false, false);
            panel->methods->Repaint(panel);
        }
    }
    self->methods->Repaint(self);
    auto memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 0x50);
    auto message = memory ? Init_140472FB0(memory, "ItemSelected", "itemID", Resolve(target) ? Resolve(target)->id : -1) : nullptr;
    self->methods->Post(self, message);
}
