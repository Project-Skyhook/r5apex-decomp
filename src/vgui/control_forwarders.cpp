#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Control
{
    const void* const* methods;

    template<class Result, class... Args>
    FORCEINLINE Result Invoke(size_t slot, Args... args)
    {
        using Method = Result (*)(Control*, Args...);
        return reinterpret_cast<Method>(methods[slot])(this, args...);
    }
};

struct Image : Control
{
    byte reserved[0x10];
    unsigned color;
};

struct RichText
{
    byte reserved[0x304];
    int range[2];
};

struct PanelState
{
    byte reserved[0x104];
    int value;
};
}

// @decomp va=0x1404bb370 symbol=MenuBar_Clear status=cleaned name=vgui::MenuBar::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuBar_Clear(Control* self)
{
    self->Invoke<void>(15, 0);
}

// @decomp va=0x1404df780 symbol=RichText_ClearRange status=cleaned name=vgui::RichTextCommon::vfunc_255 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_ClearRange(RichText* self)
{
    self->range[0] = self->range[1] = 0;
}

// @decomp va=0x1404a6040 symbol=Panel_EnableOption status=cleaned name=shared_vfunc_4a6040 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_EnableOption(Control* self, int option)
{
    self->Invoke<void>(265, option, true);
}

// @decomp va=0x1404a8f00 symbol=Image_SetColor status=cleaned name=vgui::Image::SetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_SetColor(Image* self, unsigned color)
{
    self->color = color;
    _ReadWriteBarrier();
    self->Invoke<void>(26);
}

// @decomp va=0x1404de180 symbol=RichText_SetMetric status=cleaned name=vgui::RichTextCommon::vfunc_113 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_SetMetric(Control* self, int value, bool enable)
{
    self->Invoke<void>(265, 3 * value, enable);
}

// @decomp va=0x140508880 symbol=VGuiTree_Forward261 status=cleaned name=CVGuiTree::vfunc_262 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiTree_Forward261(Control* self, void*, void* item)
{
    self->Invoke<void>(261, item);
}

// @decomp va=0x14052c380 symbol=VPanelForward_SetFloat status=cleaned name=VPanelWrapper::vfunc_6 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_SetFloat(void*, Control* panel, float value)
{
    panel->Invoke<void>(15, value);
}

// @decomp va=0x14052c830 symbol=VPanelForward_SetTarget status=cleaned name=VPanelWrapper::vfunc_77 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_SetTarget(void*, Control* panel, void* target)
{
    panel->Invoke<void>(3, target);
}

// @decomp va=0x14052c7d0 symbol=VPanelForward_SetFlag7 status=cleaned name=VPanelWrapper::vfunc_44 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_SetFlag7(void*, Control* panel, bool value)
{
    panel->Invoke<void>(7, int(value));
}

// @decomp va=0x14052c800 symbol=VPanelForward_SetFlag10 status=cleaned name=VPanelWrapper::vfunc_47 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_SetFlag10(void*, Control* panel, bool value)
{
    panel->Invoke<void>(10, int(value));
}

// @decomp va=0x1404a93c0 symbol=PanelSize_1404A93C0 status=cleaned name=shared_vfunc_4a93c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelSize_1404A93C0(Control* self, int, int)
{
    self->Invoke<void>(72, 0, 0);
}

// @decomp va=0x1404c51a0 symbol=Panel_UpdateValue status=cleaned name=shared_vfunc_4c51a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdateValue(PanelState* self, int value)
{
    if (value != self->value)
        self->value = value;
}
