// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"

namespace {
struct Slider {
    struct Methods {
        void* (*Handle)(Slider*);
        void* slots1[14];
        void (*Focus)(Slider*, int);
        void* slots16[47];
        bool (*Enabled)(Slider*);
        void* slots64[175];
        void (*SetValue)(Slider*, int, bool);
        void* slots240[2];
        void (*Range)(Slider*, int&, int&);
        void* slots243[11];
        bool (*DragOnClick)(Slider*);
        void* slots255[6];
        void (*Track)(Slider*, int&, int&, int&, int&);
        void* slots262[4];
        void (*Start)(Slider*);
    }* methods;
    byte pad[0x273];
    bool dragging;
    int left, right;
    int startLeft, startRight;
    int startX, startY;
    byte pad2[8];
    int low, high;
    byte pad3[0x4c];
    byte flags;
};
struct PanelSystem {
    struct Methods {
        void* slots[19];
        void (*Absolute)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[2];
        void (*Capture)(Input*, void*);
        void* slots3[21];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Input* input_14D40B3B8;

static FORCEINLINE void Local(Slider* self, int& x, int& y)
{
    int dx, dy;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, self->methods->Handle(self), dx, dy);
    x -= dx;
    y -= dy;
}
}

// @decomp va=0x1404edbf0 symbol=Slider_Pressed_1404EDBF0 status=cleaned name=vgui::Slider::OnMousePressed subsys=vgui_and_input
extern "C" void Slider_Pressed_1404EDBF0(Slider* self, int)
{
    if (!self->methods->Enabled(self))
        return;
    int x, y;
    input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
    Local(self, x, y);
    self->methods->Focus(self, 0);
    bool thumb = false;
    if (x >= self->left && x < self->right)
        thumb = true;
    else
    {
        int low, high;
        self->methods->Range(self, low, high);
        if (self->flags & 2)
        {
            low = self->low;
            high = self->high;
        }
        int tx, ty, w, h;
        self->methods->Track(self, tx, ty, w, h);
        if (w <= 0)
            return;
        float delta = float(high - low);
        float t = float(x - tx) / float(w - 1);
        t = 0.0f > t ? 0.0f : 1.0f < t ? 1.0f : t;
        float value = low + t * delta;
        bool drag = self->methods->DragOnClick(self);
        if (drag)
        {
            self->dragging = true;
            self->methods->Start(self);
        }
        self->methods->SetValue(self, int(value + 0.5f), true);
        if (!drag)
            return;
    }
    self->dragging = true;
    auto input = input_14D40B3B8;
    input->methods->Capture(input, self->methods->Handle(self));
    self->startLeft = self->left;
    self->startRight = self->right;
    self->startX = x;
    self->startY = y;
    if (thumb)
        self->methods->Start(self);
}
