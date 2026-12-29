// VPanel virtual interface forwarders
#include "tier0/platform.h"

namespace
{
struct Panel
{
    const void* const* methods;
};

template<class Result>
static FORCEINLINE Result Invoke(Panel* panel, size_t slot)
{
    using Method = Result (*)(Panel*);
    return reinterpret_cast<Method>(panel->methods[slot])(panel);
}

static FORCEINLINE Panel* Client(Panel* self, Panel* panel)
{
    using GetClient = Panel* (*)(Panel*, Panel*);
    return reinterpret_cast<GetClient>(self->methods[86])(self, panel);
}
}

// @decomp va=0x14052c430 symbol=VPanelForward_CallSlot20 status=cleaned name=VPanelWrapper::vfunc_14 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot20(void*, Panel* panel)
{
    return Invoke<u64>(panel, 20);
}

// @decomp va=0x14052c490 symbol=VPanelForward_GetZPos status=cleaned name=VPanelWrapper::vfunc_18 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VPanelForward_GetZPos(void*, Panel* panel)
{
    return Invoke<int>(panel, 24);
}

// @decomp va=0x14052c620 symbol=VPanelForward_CallSlot33 status=cleaned name=VPanelWrapper::vfunc_27 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot33(void*, Panel* panel)
{
    return Invoke<u64>(panel, 33);
}

// @decomp va=0x14052c6b0 symbol=VPanelForward_IsVisible status=cleaned name=VPanelWrapper::vfunc_31 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelForward_IsVisible(void*, Panel* panel)
{
    return Invoke<bool>(panel, 38);
}

// @decomp va=0x14052c6c0 symbol=VPanelForward_IsEnabled status=cleaned name=VPanelWrapper::vfunc_79 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelForward_IsEnabled(void*, Panel* panel)
{
    return Invoke<bool>(panel, 41);
}

// @decomp va=0x14052c6d0 symbol=VPanelForward_CallSlot60 status=cleaned name=VPanelWrapper::vfunc_81 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot60(void*, Panel* panel)
{
    return Invoke<u64>(panel, 60);
}

// @decomp va=0x14052c710 symbol=VPanelForward_GetChildCount status=cleaned name=VPanelWrapper::vfunc_33 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VPanelForward_GetChildCount(void*, Panel* panel)
{
    return Invoke<int>(panel, 42);
}

// @decomp va=0x14052c730 symbol=VPanelForward_CallSlot44 status=cleaned name=VPanelWrapper::vfunc_35 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot44(void*, Panel* panel)
{
    return Invoke<u64>(panel, 44);
}

// @decomp va=0x14052c770 symbol=VPanelForward_GetParent status=cleaned name=VPanelWrapper::vfunc_39 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* VPanelForward_GetParent(void*, Panel* panel)
{
    return Invoke<Panel*>(panel, 45);
}

// @decomp va=0x14052c780 symbol=VPanelForward_CallSlot46 status=cleaned name=VPanelWrapper::vfunc_40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot46(void*, Panel* panel)
{
    return Invoke<u64>(panel, 46);
}

// @decomp va=0x14052c790 symbol=VPanelForward_CallSlot47 status=cleaned name=VPanelWrapper::vfunc_41 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot47(void*, Panel* panel)
{
    return Invoke<u64>(panel, 47);
}

// @decomp va=0x14052c7c0 symbol=VPanelForward_IsPopup status=cleaned name=VPanelWrapper::vfunc_43 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelForward_IsPopup(void*, Panel* panel)
{
    return Invoke<bool>(panel, 6);
}

// @decomp va=0x14052c7e0 symbol=VPanelForward_MoveToFront status=cleaned name=VPanelWrapper::vfunc_45 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_MoveToFront(void*, Panel* panel)
{
    return Invoke<void>(panel, 8);
}

// @decomp va=0x14052c7f0 symbol=VPanelForward_MoveToBack status=cleaned name=VPanelWrapper::vfunc_46 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_MoveToBack(void*, Panel* panel)
{
    return Invoke<void>(panel, 9);
}

// @decomp va=0x14052c810 symbol=VPanelForward_Solve status=cleaned name=VPanelWrapper::vfunc_59 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_Solve(void*, Panel* panel)
{
    return Invoke<void>(panel, 36);
}

// @decomp va=0x14052c820 symbol=VPanelForward_CallSlot2 status=cleaned name=VPanelWrapper::vfunc_76 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot2(void*, Panel* panel)
{
    return Invoke<u64>(panel, 2);
}

// @decomp va=0x14052c840 symbol=VPanelForward_IsKeyBoardInputEnabled status=cleaned name=VPanelWrapper::vfunc_60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelForward_IsKeyBoardInputEnabled(void*, Panel* panel)
{
    return Invoke<bool>(panel, 49);
}

// @decomp va=0x14052c850 symbol=VPanelForward_IsMouseInputEnabled status=cleaned name=VPanelWrapper::vfunc_61 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanelForward_IsMouseInputEnabled(void*, Panel* panel)
{
    return Invoke<bool>(panel, 50);
}

// @decomp va=0x14052c860 symbol=VPanelForward_CallSlot51 status=cleaned name=VPanelWrapper::vfunc_48 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot51(void*, Panel* panel)
{
    return Invoke<u64>(panel, 51);
}

// @decomp va=0x14052c870 symbol=VPanelForward_OnCursorEntered status=cleaned name=VPanelWrapper::vfunc_49 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_OnCursorEntered(Panel* self, Panel* panel)
{
    return Invoke<void>(Client(self, panel), 27);
}

// @decomp va=0x14052c890 symbol=VPanelForward_OnCursorExited status=cleaned name=VPanelWrapper::vfunc_50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_OnCursorExited(Panel* self, Panel* panel)
{
    return Invoke<void>(Client(self, panel), 28);
}

// @decomp va=0x14052c8b0 symbol=VPanelForward_OnMouseReleased status=cleaned name=VPanelWrapper::vfunc_51 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_OnMouseReleased(Panel* self, Panel* panel)
{
    return Invoke<void>(Client(self, panel), 29);
}

// @decomp va=0x14052c8f0 symbol=VPanelForward_Think status=cleaned name=VPanelWrapper::vfunc_63 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_Think(Panel* self, Panel* panel)
{
    return Invoke<void>(Client(self, panel), 2);
}

// @decomp va=0x14052c950 symbol=VPanelForward_Repaint status=cleaned name=VPanelWrapper::vfunc_65 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelForward_Repaint(Panel* self, Panel* panel)
{
    return Invoke<void>(Client(self, panel), 5);
}

// @decomp va=0x14052cb40 symbol=VPanelForward_GetName status=cleaned name=VPanelWrapper::vfunc_75 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* VPanelForward_GetName(Panel* self, Panel* panel)
{
    return Invoke<const char*>(Client(self, panel), 22);
}

// @decomp va=0x14052cbf0 symbol=VPanelForward_GetModuleName status=cleaned name=VPanelWrapper::vfunc_87 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* VPanelForward_GetModuleName(Panel* self, Panel* panel)
{
    return Invoke<const char*>(Client(self, panel), 32);
}

// @decomp va=0x14052cc50 symbol=VPanelForward_CallSlot56 status=cleaned name=VPanelWrapper::vfunc_55 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot56(void*, Panel* panel)
{
    return Invoke<u64>(panel, 56);
}

// @decomp va=0x14052cc60 symbol=VPanelForward_CallSlot55 status=cleaned name=VPanelWrapper::vfunc_54 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot55(void*, Panel* panel)
{
    return Invoke<u64>(panel, 55);
}

// @decomp va=0x14052cc70 symbol=VPanelForward_CallSlot57 status=cleaned name=VPanelWrapper::vfunc_56 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot57(void*, Panel* panel)
{
    return Invoke<u64>(panel, 57);
}

// @decomp va=0x14052ccb0 symbol=VPanelForward_CallSlot63 status=cleaned name=VPanelWrapper::vfunc_84 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelForward_CallSlot63(void*, Panel* panel)
{
    return Invoke<u64>(panel, 63);
}
