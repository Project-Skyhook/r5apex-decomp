// Source Engine vgui: vgui::ScrollBar::ScrollBarStep implementation.
#include "tier0/platform.h"

namespace
{
struct ScrollSlider
{
    struct Methods
    {
        void* reserved[239];
        void (*SetValue)(ScrollSlider*, int);
        int (*GetValue)(ScrollSlider*);
    }* methods;
};

struct ScrollBar
{
    struct Methods
    {
        void* reserved[255];
        void (*NotifyValueChanged)(ScrollBar*, int);
    }* methods;
    byte panel[0x288];
    ScrollSlider* slider;
    int step;
    byte rangeData[4];
    bool scrollEnabled;
};
}

// @decomp va=0x1404e4aa0 symbol=ScrollBarStep_1404E4AA0 status=cleaned name=vgui::ScrollBar::ScrollBarStep subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarStep_1404E4AA0(ScrollBar* bar, int steps)
{
    if (bar->scrollEnabled)
    {
        const int value = bar->slider->methods->GetValue(bar->slider) + bar->step * steps;
        bar->slider->methods->SetValue(bar->slider, value);
        bar->methods->NotifyValueChanged(bar, value);
    }
}

