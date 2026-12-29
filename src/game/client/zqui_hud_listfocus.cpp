#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace {
struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[28];
        void* slots29[158];
        void (*Focus)(Item*);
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
extern "C" void BaseFocus_1404D3460(List*);
extern "C" List* Up_1404D3A90(List*);
extern "C" List* Down_1404D3930(List*);
extern "C" List* Left_1404D3E40(List*, bool);
extern "C" List* Right_1404D3BF0(List*, bool);
struct Input { byte pad[0x34c]; int user; };
extern "C" Input* input_14D4DCFE8;
extern "C" int Convert_140229970(int, int);
extern "C" void Key_1404C72B0(List*, int);
}

// @decomp va=0x1409438c0 symbol=List_Focus_1409438C0 status=cleaned name=PanelList::NavigateTo subsys=hud_and_rui
extern "C" void List_Focus_1409438C0(List* self)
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
    BaseFocus_1404D3460(self);
    if (self->selected)
    {
        for (int i = 0; i < self->count; ++i)
        {
            if (self->selected == self->items[i])
            {
                self->methods->Select(self, i, 1, true, true, false);
                self->selected->methods->Focus(self->selected);
                goto done;
            }
        }
    }
    self->selected = nullptr;
    {
        int direction = self->direction;
        int key;
        if (self->count > 0)
        {
            if (direction)
            {
                if (self->methods->Select(self, 0, 1, true, true, false) || Up_1404D3A90(self) == self)
                    goto done;
                key = 0x105;
            }
            else
            {
                if (self->methods->Select(self, self->count - 1, 0, true, true, false) || Down_1404D3930(self) == self)
                    goto done;
                key = 0x106;
            }
        }
        else
        {
            switch (direction)
            {
            case 0:
                if (Down_1404D3930(self) && Down_1404D3930(self) != self)
                    key = 0x106;
                else if (Up_1404D3A90(self) && Up_1404D3A90(self) != self)
                    key = 0x105;
                else
                    key = 0x106;
                break;
            case 2:
                if (Right_1404D3BF0(self, false) && Right_1404D3BF0(self, false) != self)
                    key = 0x104;
                else if (Left_1404D3E40(self, false) && Left_1404D3E40(self, false) != self)
                    key = 0x103;
                else
                    key = 0x104;
                break;
            case 3:
                if (Left_1404D3E40(self, false) && Left_1404D3E40(self, false) != self)
                    key = 0x103;
                else if (Right_1404D3BF0(self, false) && Right_1404D3BF0(self, false) != self)
                    key = 0x104;
                else
                    key = 0x103;
                break;
            default:
                if (Up_1404D3A90(self) && Up_1404D3A90(self) != self)
                    key = 0x105;
                else if (Down_1404D3930(self) && Down_1404D3930(self) != self)
                    key = 0x106;
                else
                    key = 0x105;
                break;
            }
        }
        Key_1404C72B0(self, Convert_140229970(key, input_14D4DCFE8->user));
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
