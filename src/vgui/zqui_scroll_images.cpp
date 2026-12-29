// VGUI: updates button image assignments for vgui::ScrollBar.
#include "tier0/platform.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* (*Handle)(Image*);
    }* methods;
    byte reserved[0x1fc];
    float alpha;
};
struct Slider
{
    struct Methods
    {
        void* slots[72];
        void (*Layout)(Slider*, bool, bool);
        void* slots2[14];
        bool (*NeedsLayout)(Slider*);
        void* slots3[157];
        int (*TrackSize)(Slider*);
        void* unused;
        void (*Thumb)(Slider*, int&, int&);
    }* methods;
};
struct ScrollBar
{
    struct Methods
    {
        void* slots[240];
        int (*Value)(ScrollBar*);
        void* slot1;
        void (*Range)(ScrollBar*, int&, int&);
        void* slot2;
        int (*Window)(ScrollBar*);
        bool (*Vertical)(ScrollBar*);
        void* slots2[4];
        Slider* (*GetSlider)(ScrollBar*);
    }* methods;
    byte pad[0x2a0];
    Image* up;
    Image* track;
    Image* down;
    Image* thumb;
};
struct Panels
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Pos(void*, int&, int&) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Size(void*, int&, int&) = 0;

};
extern "C" Panels* g_Panels_14D40B358;
extern "C" void SetBounds_1404C3930(Image*, int, int, int, int);
}

// @decomp va=0x1404e4db0 symbol=ScrollBar_UpdateImages_1404E4DB0 status=cleaned name=vgui::ScrollBar::UpdateImages subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_UpdateImages_1404E4DB0(ScrollBar* self)
{
    if (self->up && self->down)
    {
        int low, high;
        self->methods->Range(self, low, high);
        int value = self->methods->Value(self);
        int maximum = high - self->methods->Window(self);
        self->up->alpha = float(value - low <= 0 ? 90 : 255);
        self->down->alpha = float(value >= (maximum >= 0 ? maximum : 0) ? 90 : 255);
    }
    if (self->track && self->thumb)
    {
        auto slider = self->methods->GetSlider(self);
        if (slider && slider->methods->TrackSize(slider) > 0)
        {
            int x, y, width, height;
            auto track = self->track;
            auto panels = g_Panels_14D40B358;
            panels->Pos(track->methods->Handle(track), x, y);
            panels = g_Panels_14D40B358;
            panels->Size(track->methods->Handle(track), width, height);
            if (slider->methods->NeedsLayout(slider))
                slider->methods->Layout(slider, true, false);
            int start, end;
            slider->methods->Thumb(slider, start, end);
            if (self->methods->Vertical(self))
                SetBounds_1404C3930(self->thumb, x, y + start, width, end - start);
            else
                SetBounds_1404C3930(self->thumb, x + start, 0, end - start, height);
        }
    }
}
