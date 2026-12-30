#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};

struct Slider : Panel
{
    byte reserved[0x2cb];
    bool dragging;
    byte reserved2[0x14];
    Panel* track;
    byte reserved3[0x20];
    bool reversed;
    byte reserved4[7];
    float minimum;
    float maximum;
};

struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int&, int&);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[3];
        void (*GetPosition)(PanelManager*, void*, int&, int&);
        void* slots1[8];
        void (*GetSize)(PanelManager*, void*, int&, int&);
        void* slots2[6];
        void (*GetAbsolutePosition)(PanelManager*, void*, int&, int&);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void SetSliderValue_14094DD90(Slider*, float, bool);
}

// @decomp va=0x14094fa30 symbol=UpdateSlider_14094FA30 status=cleaned name=HudSlider::UpdateFromCursor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateSlider_14094FA30(Slider* slider, bool beginDrag)
{
    int cursorX, cursorY;
    auto input = g_Input_14D40B3B8;
    input->methods->GetCursorPosition(input, cursorX, cursorY);
    auto track = slider->track;
    if (!track)
        return;

    int x, y, parentX, parentY;
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetPosition(manager, track->methods->Handle(track), x, y);

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    methods->GetAbsolutePosition(manager, slider->methods->Handle(slider), parentX, parentY);
    x += parentX;
    track = slider->track;
    _ReadBarrier();
    y += parentY;

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    int width, height;
    methods->GetSize(manager, track->methods->Handle(track), width, height);
    const int trackWidth = width;

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    track = slider->track;
    methods->GetSize(manager, track->methods->Handle(track), parentY, parentX);
    if (!slider->dragging &&
        (cursorX < x || cursorX > x + trackWidth || cursorY < y || cursorY > y + parentX))
        return;

    const float minimum = slider->minimum;
    const float maximum = slider->maximum;
    if (trackWidth > 0)
    {
        float fraction = static_cast<float>(cursorX - x) / static_cast<float>(trackWidth);
        fraction = fraction < 0.0f ? 0.0f : (fraction > 1.0f ? 1.0f : fraction);
        if (slider->reversed)
            fraction = 1.0f - fraction;
        SetSliderValue_14094DD90(slider, minimum + (maximum - minimum) * fraction, false);
        if (beginDrag)
            slider->dragging = true;
    }
}

extern "C" void BaseMouseRelease_1404D0540(Slider*);

// @decomp va=0x14094f710 symbol=EndSliderDrag_14094F710 status=cleaned name=EndSliderDrag subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void EndSliderDrag_14094F710(Slider* slider)
{
    BaseMouseRelease_1404D0540(slider);
    if (!slider->dragging)
        return;
    int x;
    struct
    {
        int y, parentX, parentY, width, cursorX, cursorY, height;
    } pos;
    auto input = g_Input_14D40B3B8;
    slider->dragging = false;
    input->methods->GetCursorPosition(input, pos.cursorX, pos.cursorY);
    auto track = slider->track;
    if (!track)
        return;

    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetPosition(manager, track->methods->Handle(track), x, pos.y);

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    methods->GetAbsolutePosition(manager, slider->methods->Handle(slider), pos.parentX, pos.parentY);
    x += pos.parentX;
    track = slider->track;
    _ReadBarrier();
    pos.y += pos.parentY;

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    methods->GetSize(manager, track->methods->Handle(track), pos.width, pos.height);
    const int trackWidth = pos.width;

    manager = g_PanelManager_14D40B358;
    methods = manager->methods;
    track = slider->track;
    int& trackHeight = pos.parentY;
    methods->GetSize(manager, track->methods->Handle(track), pos.parentX, trackHeight);
    if (pos.cursorX < x || pos.cursorX > x + trackWidth || pos.cursorY < pos.y || pos.cursorY > pos.y + trackHeight)
    {
        using Leave = void (*)(Slider*);
        (*reinterpret_cast<Leave**>(slider))[0x368 / 8](slider);
    }
}
