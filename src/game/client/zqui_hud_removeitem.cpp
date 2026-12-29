#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[28];
        void (*Delete)(Item*);
    }* methods;
};
struct Listener {
    struct Methods {
        void* slot;
        void (*Notify)(Listener*, int);
    }* methods;
};
struct List {
    struct Methods {
        void* slots[24];
        const char* (*Name)(List*);
        void* slots25[47];
        void (*InvalidateLayout)(List*, bool, bool);
        void* slots73[196];
        bool (*Select)(List*, u16, int, bool, bool, bool);
    }* methods;
    byte pad[0x148];
    Listener* listeners[2];
    byte pad2[0x178];
    int depth;
    int unused;
    s64 saved;
    Item** items;
    byte pad3[16];
    int count;
    byte pad4[0x8c];
    Item* selected;
};
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[78];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
struct KeyValues;
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
extern "C" KeySystem keys_141F105C0;
extern "C" KeyValues* Message_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Post_1404C4FB0(List*, KeyValues*);
extern "C" void Update_1409442B0(List*);
}

// @decomp va=0x140941750 symbol=List_RemoveItem_140941750 status=cleaned name=PanelList::RemoveItem subsys=hud_and_rui
extern "C" bool List_RemoveItem_140941750(List* self, u16 index, bool destroy)
{
    if (index >= self->count)
        return false;
    if (self->selected == self->items[index])
    {
        _ReadWriteBarrier();
        if (self->depth++ < 1)
        {
            s64 saved;
            if (!self->selected)
                saved = -1;
            else
            {
                void* handle = self->selected->methods->Handle(self->selected);
                saved = vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle);
            }
            self->saved = saved;
        }
        if (!self->methods->Select(self, 0 < index ? index - 1 : 0, 1, true, false, false) &&
            !self->methods->Select(self, index < self->count - 1 ? index + 1 : self->count - 1, 0, true, false, false))
            self->selected = nullptr;
        if (--self->depth <= 0)
        {
            void* handle = vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, self->saved);
            Item* previous = !handle ? nullptr : panels_14D40B358->methods->GetPanel(panels_14D40B358, handle, "ClientDLL");
            if (self->selected != previous)
            {
                for (int i = 0; i < 2; ++i)
                {
                    auto listener = self->listeners[i];
                    if (listener)
                        listener->methods->Notify(listener, 3);
                }
            }
        }
    }
    Update_1409442B0(self);
    if (destroy)
        self->items[index]->methods->Delete(self->items[index]);
    ptrdiff_t remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->items[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))], &self->items[index + 1], remaining * sizeof(Item*));
    --self->count;
    self->methods->InvalidateLayout(self, false, false);
    void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
    auto message = memory ? Message_140472DC0(memory, "OnItemRemoved", "panelName", self->methods->Name(self)) : nullptr;
    Post_1404C4FB0(self, message);
    return true;
}
