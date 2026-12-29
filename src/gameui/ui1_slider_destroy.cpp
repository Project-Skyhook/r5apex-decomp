// Source Engine gameui: BaseModUI::SliderControl::vfunc_37 (DeleteSliderControl) implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct SliderBinding
{
    byte data[0x10];
};
struct Slider
{
    const void* methods;
    byte reserved[0x328];
    SliderBinding* current;
    SliderBinding* pending;
    BufferCleanup::Buffer command;
    size_t commandLength;
    byte tail[8];
};
extern "C" char g_SliderMethods_14148D608[];
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void DestroyBase_14049E930(Slider*);
}

// @decomp va=0x14094dc20 symbol=DeleteSliderControl_14094DC20 status=cleaned name=BaseModUI::SliderControl::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Slider* DeleteSliderControl_14094DC20(Slider* slider, unsigned flags)
{
    slider->methods = g_SliderMethods_14148D608;
    if (slider->current)
        Delete_14117FCF0(slider->current, sizeof(SliderBinding));
    slider->current = nullptr;
    if (slider->pending)
        Delete_14117FCF0(slider->pending, sizeof(SliderBinding));
    slider->pending = nullptr;
    slider->commandLength = 0;
    BufferCleanup::Purge(slider->command);
    DestroyBase_14049E930(slider);
    if (flags & 1)
        Delete_14117FCF0(slider, sizeof(*slider));
    return slider;
}
