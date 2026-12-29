#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x240 - 0x138];
        void (*InvalidateLayout)(Panel*, bool, bool);
        byte pad248[0x288 - 0x248];
        void (*GetSize)(Panel*, int&, int&);
        byte pad290[0x788 - 0x290];
        bool (*IsVertical)(Panel*);
        byte pad790[0x7d0 - 0x790];
        bool (*IsScrollBarVisible)(Panel*);
        byte pad7D8[0x7f0 - 0x7d8];
        void (*SetButtonsVisible)(Panel*, bool);
        byte pad7F8[0x828 - 0x7f8];
        void (*Update)(Panel*);
    }* methods;
    byte pad[0x280 - 8];
    Panel* first;
    Panel* second;
    Panel* slider;
    byte gap[0x2a2 - 0x298];
    bool autoButtons;
    byte reserved;
    bool autoVisible;
    byte padding[3];
    Panel* firstImage;
    Panel* sliderImage;
    Panel* secondImage;
    Panel* thumb;
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetPos(m, methods->GetHandle(this), x, y);
    }
    FORCEINLINE void GetBounds(int& x, int& y, int& w, int& h)
    {
        GetPos(x, y);
        GetSize(w, h);
    }
};
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
extern "C" void Layout_1404C91E0(Panel*);
}

// @decomp va=0x1404e4380 symbol=PerformLayout_1404E4380 status=cleaned name=ScrollBar_PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PerformLayout_1404E4380(Panel* self)
{
    if (self->slider)
    {
        int w, h;
        self->methods->GetSize(self, w, h);
        if (self->slider->methods->IsVertical(self->slider))
        {
            SetBounds_1404C3930(self->slider, 0, w, w, h - 2 * w + 1);
            SetBounds_1404C3930(self->first, 0, 0, w, w);
            SetBounds_1404C3930(self->second, 0, h - w, w, w);
        }
        else
        {
            SetBounds_1404C3930(self->slider, h, 0, w - 2 * h + 1, h);
            SetBounds_1404C3930(self->first, 0, 0, h, h);
            SetBounds_1404C3930(self->second, w - h, 0, h, h);
        }

        int x, y;
        if (self->firstImage)
        {
            self->first->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->firstImage, x, y, w, h);
        }
        if (self->secondImage)
        {
            self->second->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->secondImage, x, y, w, h);
        }
        if (self->sliderImage)
        {
            self->slider->GetBounds(x, y, w, h);
            SetBounds_1404C3930(self->sliderImage, x, y, w, h);
        }
        if (self->thumb)
            SetBounds_1404C3930(self->thumb, 0, w, w, w);
        self->slider->methods->InvalidateLayout(self->slider, false, false);
        self->methods->Update(self);
    }
    if (self->autoButtons)
        self->methods->SetButtonsVisible(self, self->slider->methods->IsScrollBarVisible(self->slider));
    if (self->autoVisible)
        self->methods->SetVisible(self, self->slider->methods->IsScrollBarVisible(self->slider));
    Layout_1404C91E0(self);
}
