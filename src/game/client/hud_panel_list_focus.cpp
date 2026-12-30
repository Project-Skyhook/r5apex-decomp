#include "tier0/platform.h"

namespace
{
struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[14];
        void (*Focus)(Item*, int);
        void* slots16[13];
        void (*Remove)(Item*);
        void* slots30[0x5e0 / 8 - 30];
        void (*Deselect)(Item*);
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
        void* first;
        void (*Refresh)(List*);
        void* slots[22];
        const char* (*Name)(List*);
        void* slots25[47];
        void (*InvalidateLayout)(List*, bool, bool);
        void* slots73[196];
        bool (*Select)(List*, u16, int, bool, bool, bool);
    }* methods;
    byte pad0[16];
    int direction;
    byte pad[0x134];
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
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
extern "C" void Sub_1404D34D0(void* self);
extern "C" void BaseFocus_14049F920(List*);
}

// @decomp va=0x140943bf0 symbol=List_Focus_140943BF0 status=cleaned name=PanelList::FocusSelection subsys=hud_and_rui
extern "C" void List_Focus_140943BF0(List* self)
{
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
    BaseFocus_14049F920(self);
    Item* current = self->selected;
    if (!current)
    {
        self->methods->Refresh(self);
        if (!self->count)
            goto done;
        self->selected = current = self->items[0];

    }

    for (int i = 0; i < self->count; ++i)
    {
        if (current == self->items[i])
        {
            self->methods->Select(self, i, 1, true, true, false);
            self->selected->methods->Focus(self->selected, 0);
            break;
        }
    }
done:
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

// @decomp va=0x1409419d0 symbol=List_Clear_1409419D0 status=cleaned name=PanelList::Clear subsys=hud_and_rui
extern "C" void List_Clear_1409419D0(List* self)
{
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
    for (u16 i = 0; i < self->count; ++i)
    {
        auto item = self->items[i];
        item->methods->Remove(item);
    }
    static_cast<volatile int&>(self->count) = 0;
    self->selected = nullptr;
    static_cast<List::Methods* volatile&>(self->methods)->InvalidateLayout(self, false, false);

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

// @decomp va=0x140943d60 symbol=List_Deselect_140943D60 status=cleaned name=PanelList::Deselect subsys=hud_and_rui
extern "C" void List_Deselect_140943D60(List* self)
{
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
    if (self->selected)
    {
        self->selected->methods->Deselect(self->selected);
        self->selected = nullptr;
    }
    Sub_1404D34D0(self);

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
