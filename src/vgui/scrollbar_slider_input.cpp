// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Input
{
    struct Methods
    {
        void* pad00[2];
        void (*SetMouseCapture)(Input*, void*);
        void* pad18[5];
        void (*GetCursorPos)(Input*, int*, int*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* pad00[19];
        void (*GetAbsPos)(Panel*, void*, int*, int*);
    }* methods;
};
struct Slider
{
    struct Methods
    {
        void* (*GetVPanel)(Slider*);
        void* pad08[80];
        void (*GetSize)(Slider*, int*, int*);
        void* pad290[157];
        void (*SetValue)(Slider*, int);
        int (*GetValue)(Slider*);
    }* methods;
    byte pad08[0x273];
    bool vertical;
    bool dragging;
    byte pad27D[0x3];
    int low;
    int high;
    int start;
    int end;
    int x;
    int y;
    int min;
    int max;
    int value;
    int page;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" Panel* g_Panel_14D40B358;
}

// @decomp va=0x1404e55d0 symbol=ScrollBarSlider_UpdateValue status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_UpdateValue(Slider* self)
{
    int w, h;
    self->methods->GetSize(self, &w, &h);
    --w;
    --h;
    float range = float(self->max - self->min);
    float value = float(self->value - self->min);
    float page = float(self->page);
    float knob = float(self->low);
    if (page > 0.0f)
    {
        if (range <= 0.0f)
            range = 1.0f;
        float length = float(!self->vertical ? w : h);
        float width = float(!self->vertical ? h : w);
        float size = (page / range) * length;
        if (size < width)
            size = width;
        float available = length - size;
        if (available == 0.0f)
            value = 0.0f;
        else
            value = (knob / available) * (range - page);
    }

    int result;
    int maximum = self->max - self->page;
    if (float(fabs(double(page + value - float(self->max)))) < range * 0.01f)
        result = maximum;
    else
        result = int(double(float(self->min) + value) + 0.5);
    result = result >= maximum ? maximum : result;
    self->value = result >= self->min ? result : self->min;
}

// @decomp va=0x1404e5dd0 symbol=ScrollBarSlider_MousePressed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_MousePressed(Slider* self, int)
{
    int x, y;
    g_Input_14D40B3B8->methods->GetCursorPos(g_Input_14D40B3B8, &x, &y);
    int px, py;
    auto panel = g_Panel_14D40B358;
    panel->methods->GetAbsPos(panel, self->methods->GetVPanel(self), &px, &py);
    x -= px;
    y -= py;
    if (self->vertical)
    {
        if (y >= self->low && y < self->high)
        {
            self->dragging = true;
            auto input = g_Input_14D40B3B8;
            input->methods->SetMouseCapture(input, self->methods->GetVPanel(self));
            self->start = self->low;
            self->end = self->high;
            self->x = x;
            self->y = y;
        }
        else if (y < self->low)
        {
            int value = self->methods->GetValue(self);
            self->methods->SetValue(self, value - self->page);
        }
        else if (y >= self->high)
        {
            int value = self->methods->GetValue(self);
            self->methods->SetValue(self, value + self->page);
        }
    }
    else
    {
        if (x >= self->low && x < self->high)
        {
            self->dragging = true;
            auto input = g_Input_14D40B3B8;
            input->methods->SetMouseCapture(input, self->methods->GetVPanel(self));
            self->start = self->low;
            self->end = self->high;
            self->x = x;
            self->y = y;
        }
        else if (x < self->low)
        {
            int value = self->methods->GetValue(self);
            self->methods->SetValue(self, value - self->page);
        }
        else if (x >= self->high)
        {
            int value = self->methods->GetValue(self);
            self->methods->SetValue(self, value + self->page);
        }
    }
}
