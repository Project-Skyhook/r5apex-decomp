#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[37];
        void (*Show)(Item*, bool);
        void* slots39[24];
        bool (*Enabled)(Item*);
        void* slots64[123];
        void (*Focus)(Item*);
        void (*Blur)(Item*);
        void* slots189[50];
        void (*Scroll)(Item*, int);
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
        void* slots25[19];
        void (*Post)(List*, void*, KeyValues*, float);
        void* slot45;
        Item* (*Parent)(List*);
        void* slots47[224];
        void (*Selected)(List*, u16);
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
    byte pad4[0x84];
    Item* viewport;
    Item* selected;
    Item* scrollbar;
    byte pad5[0x18];
    int gap;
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
        void* slots[3];
        void (*Pos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*Size)(PanelSystem*, void*, int&, int&);
        void* slots13[65];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
struct Input {
    struct Methods {
        void* slots[21];
        void* (*Focused)(Input*);
        void* slots22[10];
        const char* (*Module)(Input*);
    }* methods;
};
struct Engine {
    struct Methods {
        void* slots[282];
        bool (*CanPlay)(Engine*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[103];
        void (*Play)(Surface*, const char*);
    }* methods;
};
extern "C" Input* input_14D4DCFE8;
extern "C" Engine* engine_14D415040;
extern "C" Surface* surface_14D40B3B0;
extern "C" KeyValues* Message_140472DC0(void*, const char*, const char*, const char*);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" void Post_1404C4FB0(List*, KeyValues*);

static FORCEINLINE void Bounds(Item* panel, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, panel->methods->Handle(panel), x, y);
    panels = panels_14D40B358;
    panels->methods->Size(panels, panel->methods->Handle(panel), w, h);
}
}

// @decomp va=0x140941b10 symbol=List_Select_140941B10 status=cleaned name=PanelList::SelectItem subsys=hud_and_rui
extern "C" bool List_Select_140941B10(List* self, u16 index, int, bool notify, bool force, bool silent)
{
    bool changed = false;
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
    Item* item = self->items[index];
    if (item)
    {
        Item* previous = self->selected;
        if (item != previous && item->methods->Enabled(item))
        {
            changed = true;
            if (self->selected)
            {
                auto unselect = new KeyValues("PanelUnSelected");
                self->methods->Post(self, self->selected->methods->Handle(self->selected), unselect, 0.0f);
            }
            self->selected = self->items[index];
            self->selected->methods->Show(self->selected, true);
            int i = 0;
            if (self->count != _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)))
            {
                do
                {
                    if (i != _mm_cvtsi128_si32(_mm_cvtsi32_si128(index)))
                        self->items[i]->methods->Blur(self->items[i]);
                } while (++i != self->count);
            }

            Item* active = self->selected;
            if (!active)
                active = self->methods->Parent(self);
            if (!previous)
                previous = self->methods->Parent(self);
            auto input = input_14D4DCFE8;
            auto panels = panels_14D40B358;
            auto focus = panels->methods->GetPanel(panels, input->methods->Focused(input), input->methods->Module(input));
            bool other = focus && focus != previous;
            bool restore = !force && other && previous != active;
            active->methods->Focus(active);
            if (restore)
            {
                active->methods->Blur(active);
                focus->methods->Focus(focus);
            }
            if (notify)
                self->methods->Selected(self, index);

            int x, y, w, h, ix, iy, iw, ih;
            Bounds(self->viewport, x, y, w, h);
            Bounds(self->selected, ix, iy, iw, ih);
            if (h > 0)
            {
                if (iy < y)
                    self->scrollbar->methods->Scroll(self->scrollbar, index * (ih + self->gap));
                else if (iy + ih > y + h)
                {
                    int offset = (index + 1) * (ih + self->gap) - h;
                    self->scrollbar->methods->Scroll(self->scrollbar, offset <= 0 ? 0 : offset);
                }
            }
            if (!silent && engine_14D415040->methods->CanPlay(engine_14D415040))
                surface_14D40B3B0->methods->Play(surface_14D40B3B0, "UI_Menu_Focus");
            auto select = new KeyValues("PanelSelected");
            self->methods->Post(self, self->selected->methods->Handle(self->selected), select, 0.0f);
            void* memory = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 80);
            auto message = memory ? Message_140472DC0(memory, "OnItemSelected", "panelName", self->methods->Name(self)) : nullptr;
            if (auto field = Find_1404744E0(message, "index", true))
            {
                *reinterpret_cast<int*>(&field->data) = index;
                *reinterpret_cast<byte*>(&field->type) = 2;
            }
            Post_1404C4FB0(self, message);
        }
    }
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
    return changed;
}
