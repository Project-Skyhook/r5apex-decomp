// Source Engine gameui: BaseModUI::SliderControl::vfunc_206 (SliderControl_UpdateDrag) implementation.
#include "tier0/platform.h"

namespace
{
struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int*, int*);
        void* slots2[4];
        bool (*IsMouseDown)(Input*, int);
        void* slots3[4];
        bool (*IsKeyDown)(Input*, int);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*ToHandle)(VGui*, void*);
    }* methods;
};
struct SliderDrag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
    byte pad[4];
    int startX, startY, lastX, lastY;
};
struct Slider
{
    struct Methods
    {
        void* (*Handle)(Slider*);
        void* slots[206];
        void (*OnDragStarted)(Slider*);
    }* methods;
    byte reserved[0x28];
    SliderDrag* drag;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" void UpdateSlider_14094FA30(Slider*, bool);
}

// @decomp va=0x14094f600 symbol=SliderControl_UpdateDrag_14094F600 status=cleaned name=BaseModUI::SliderControl::vfunc_206 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_UpdateDrag_14094F600(Slider* slider)
{
    if ((g_Input_14D40B3B8->methods->IsMouseDown(g_Input_14D40B3B8, 0x6c) ||
         g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x73)) &&
        slider->drag->enabled && !slider->drag->dragging)
    {
        auto vgui = g_VGui_14D40B3C0;
        auto methods = vgui->methods;
        auto handle = methods->ToHandle(vgui, slider->methods->Handle(slider));
        auto input = g_Input_14D40B3B8;
        g_DraggingSlider_1417386C8 = handle;
        slider->drag->moved = false;
        slider->drag->dragging = true;
        auto drag = slider->drag;
        input->methods->GetCursorPosition(input, &drag->startX, &drag->startY);
        slider->drag->lastX = slider->drag->startX;
        slider->drag->lastY = slider->drag->startY;
        slider->methods->OnDragStarted(slider);
    }
    UpdateSlider_14094FA30(slider, true);
}

