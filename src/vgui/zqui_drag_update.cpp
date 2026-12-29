// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier1/utl_buffer_purge.h"

namespace {

struct Picks;
struct State
{
    bool enabled, pad, dragging, started;
    byte reserved[0x14];
    byte items[0x44];
    float delay;
    s64 target;
    int start;
    bool shown;
    s64 menu;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[36];
        void (*Delete)(Panel*, int);
        void (*Visible)(Panel*, bool);
        void* slots39[122];
        bool (*SetupMenu)(Panel*, Panel*, Picks*);
        void (*Hover)(Panel*, Picks*);
        void* slot163;
        State* (*Drag)(Panel*);
        void* slots165[11];
        int (*Cursor)(Panel*, void*);
        void* slots177[30];
        void (*Release)(Panel*);
        void (*Finish)(Panel*, bool, int, bool);
        void* slot209;
        void (*GetItems)(Panel*, Picks*);
        void* slots211[70];
        void (*Armed)(Panel*, bool);
        int (*Count)(Panel*);
        int (*Item)(Panel*, int);
    }* methods;
    byte padding[0x28];
    State* drag;
};
struct Surface
{
    struct Methods
    {
        void* slots[67];
        void (*SetCursor)(Surface*, int);
        void* slots68[42];
        void (*Popup)(Surface*, void*);
    }* methods;
};
struct Clock
{
    struct Methods
    {
        void* slots[6];
        int (*Millis)(Clock*);
    }* methods;
};
extern "C" Clock* clock_14D40B370;
struct Input {
    struct Methods {
        void* slots[8];
        void (*Cursor)(Input*, int&, int&);
        void* slots9[4];
        bool (*MouseDown)(Input*, int);
        void* slots14[4];
        bool (*KeyDown)(Input*, int);
    }* methods;
};
struct Picks {
    BufferCleanup::Buffer storage;
    int count;
    FORCEINLINE ~Picks()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Input* input_14D40B3B8;
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[32];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" VGui* vgui_14D40B3C0;
}

static FORCEINLINE Panel* Resolve(s64 target)
{
    void* handle = target == -1 ? nullptr : vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, target);
    return handle ? panels_14D40B358->methods->Lookup(panels_14D40B358, handle, module_167F4FAF0) : nullptr;
}


namespace
{
extern "C" Panel* Get_1404CDEA0(s64*);
extern "C" Panel* InitMenu_14050C1B0(void*, Panel*, const char*);
extern "C" void Assign_1404CDEF0(s64*, Panel*);
extern "C" void Position_1404C37E0(Panel*, int, int);
extern "C" void Mouse_1404C82D0(Panel*, bool, bool);
extern "C" void Select_140510DF0(Panel*, int);
extern "C" Panel* Item_14050EE60(Panel*, int);

static FORCEINLINE void* Allocate(size_t size)
{
    using namespace BufferCleanup;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    using Alloc = void* (*)(IMemAlloc*, size_t);
    return (*reinterpret_cast<Alloc**>(g_pMemAlloc))[1](g_pMemAlloc, size);
}
}

// @decomp va=0x1404C6A70 symbol=Drag_Update_1404C6A70 status=cleaned name=vgui::Panel::UpdateDrag subsys=vgui_and_input
extern "C" void Drag_Update_1404C6A70(Panel* self)
{
    if (!self->drag->enabled || !self->drag->dragging || !self->drag->started)
        return;
    if (input_14D40B3B8->methods->KeyDown(input_14D40B3B8, 70))
    {
        self->methods->Release(self);
        self->methods->Finish(self, true, -1, true);
        return;
    }
    if (!Resolve(self->drag->target))
        return;
    if (!input_14D40B3B8->methods->MouseDown(input_14D40B3B8, 108))
    {
        self->methods->Release(self);
        self->methods->Finish(self, true, -1, false);
        return;
    }

    auto target = Resolve(self->drag->target);
    auto surface = surface_14D40B3B0;
    surface->methods->SetCursor(surface, target->methods->Cursor(target, self->drag->items));
    if (self->drag->shown)
        return;
    auto state = reinterpret_cast<State*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self->drag)));
    float elapsed = (clock_14D40B370->methods->Millis(clock_14D40B370) - state->start) * 0.001f;
    target = Resolve(state->target);
    float delay = target->methods->Drag(target)->delay;
    if (delay != 0.0f && elapsed >= delay)
    {
        self->drag->shown = true;
        Picks picks;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&picks.storage), _mm_setzero_si128());
        picks.storage.growSize = 0;
        picks.count = 0;
        self->methods->GetItems(self, &picks);
        int x, y;
        input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
        if (Resolve(self->drag->menu))
        {
            if (auto old = Resolve(self->drag->menu))
                old->methods->Delete(old, 1);
        }
        void* storage = Allocate(0x598);
        auto menu = storage ? InitMenu_14050C1B0(storage, Get_1404CDEA0(&self->drag->target), "DropContext") : nullptr;
        target = Resolve(self->drag->target);
        if (target->methods->SetupMenu(target, menu, &picks))
        {
            Assign_1404CDEF0(&self->drag->menu, menu);
            Position_1404C37E0(menu, x, y);
            menu->methods->Visible(menu, true);
            Mouse_1404C82D0(menu, true, false);
            surface = surface_14D40B3B0;
            surface->methods->Popup(surface, menu->methods->Handle(menu));
            if (menu->methods->Count(menu) > 0)
            {
                int id = menu->methods->Item(menu, 0);
                Select_140510DF0(menu, id);
                auto item = Item_14050EE60(menu, id);
                item->methods->Armed(item, true);
            }
        }
        else if (menu)
            menu->methods->Delete(menu, 1);
        target = Resolve(self->drag->target);
        target->methods->Hover(target, &picks);
    }
}
