#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[7];
        void (*Insets)(Panel*, int&, int&, int&, int&);
        void* slot9[30];
        bool (*Visible)(Panel*);
        void* slot40[22];
        void (*SetEnabled)(Panel*, bool);
        void* slot63[178];
        void (*SetRange)(Panel*, int, int);
        void* slot242;
        void (*SetRangeWindow)(Panel*, int);
        void* slot244[7];
        void (*SetStep)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Row { Panel* item; void* data; };
struct List : Panel {
    byte pad[0x288];
    Panel* scroll;
    Row* rows;
    byte pad2[0x48];
    int window;
    int reserved;
    int* order;
    byte pad3[16];
    int count;
};
}
extern "C" PanelSystem* panels_14D40B358;

// @decomp va=0x14050e6c0 symbol=List_LayoutScroll_14050E6C0 status=cleaned name=vgui::List_LayoutScroll subsys=vgui_and_input
extern "C" void List_LayoutScroll_14050E6C0(List* self)
{
    self->scroll->methods->SetEnabled(self->scroll, false);
    self->scroll->methods->SetRangeWindow(self->scroll, self->window);
    int visible = 0;
    const int count = self->count;
    for (int i = 0; i < count; ++i) {
        Panel* item = self->rows[self->order[i]].item;
        if (item->methods->Visible(item)) ++visible;
    }
    self->scroll->methods->SetRange(self->scroll, 0, visible);
    self->scroll->methods->SetStep(self->scroll, 1);
    PanelSystem* system;
    int w, h, l, t, r, b, sw, sh, width, height;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    self->methods->Insets(self, l, r, t, b);
    w -= r;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), sw, sh);
    const int x = w - sw;
    system = panels_14D40B358;
    system->methods->SetPos(system, self->scroll->methods->Handle(self->scroll), x, 1);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), width, height);
    const int scrollHeight = h - t - b;
    system = panels_14D40B358;
    const int scrollWidth = width;
    Panel* scroll = self->scroll;
    PanelSystem* panels = system;
    panels->methods->SetSize(panels, scroll->methods->Handle(scroll), scrollWidth, scrollHeight);
}
