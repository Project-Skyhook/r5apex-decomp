// VGUI TreeViewSubPanel, MenuItem, SchemeManager, and VPanelWrapper forwarders
#include "tier0/platform.h"

namespace
{
struct Interface
{
    const void* const* methods;
};

template<class Result, class... Args>
static FORCEINLINE Result Invoke(Interface* obj, size_t slot, Args... args)
{
    using Method = Result (*)(Interface*, Args...);
    return reinterpret_cast<Method>(obj->methods[slot])(obj, args...);
}
}

extern "C" void Sub_1404C98C0(void* self, void* scheme);

static FORCEINLINE Interface* Slider(byte* self)
{
    return *reinterpret_cast<Interface**>(self + 0x280);
}

// @decomp va=0x140504720 symbol=TreeViewSubPanel_ApplyScheme status=cleaned name=vgui::TreeViewSubPanel::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeViewSubPanel_ApplyScheme(Interface* self, void* scheme)
{
    Sub_1404C98C0(self, scheme);
    Invoke<void>(self, 74, false);
}

// @decomp va=0x1404bd300 symbol=MenuItem_Forward104 status=cleaned name=vgui::MenuItem::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 MenuItem_Forward104(Interface* self)
{
    return Invoke<u64>(Invoke<Interface*>(self, 46), 104);
}

// @decomp va=0x140523fc0 symbol=SchemeManager_GetLanguage status=cleaned name=CSchemeManager::GetLanguage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* SchemeManager_GetLanguage(Interface* self)
{
    return Invoke<const char*>(Invoke<Interface*>(self, 18), 29);
}

// @decomp va=0x14052cb20 symbol=VPanelWrapper_Forward74 status=cleaned name=VPanelWrapper::vfunc_74 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelWrapper_Forward74(Interface* self, Interface* panel)
{
    return Invoke<u64>(Invoke<Interface*>(self, 86, panel), 21);
}

// @decomp va=0x140940950 symbol=Panel_ForwardNavigation183 status=cleaned name=Panel_PassNavigationToParent::vfunc_183 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Interface* Panel_ForwardNavigation183(Interface* self)
{
    return Invoke<Interface*>(Invoke<Interface*>(self, 46), 183);
}

// @decomp va=0x140940970 symbol=Panel_ForwardNavigation184 status=cleaned name=Panel_PassNavigationToParent::vfunc_184 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Interface* Panel_ForwardNavigation184(Interface* self)
{
    return Invoke<Interface*>(Invoke<Interface*>(self, 46), 184);
}

// @decomp va=0x140940990 symbol=Panel_ForwardNavigation186 status=cleaned name=Panel_PassNavigationToParent::vfunc_186 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Interface* Panel_ForwardNavigation186(Interface* self)
{
    return Invoke<Interface*>(Invoke<Interface*>(self, 46), 186);
}

// @decomp va=0x1409409b0 symbol=Panel_ForwardNavigation185 status=cleaned name=Panel_PassNavigationToParent::vfunc_185 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Interface* Panel_ForwardNavigation185(Interface* self)
{
    return Invoke<Interface*>(Invoke<Interface*>(self, 46), 185);
}

// @decomp va=0x140939940 symbol=RuiScrollBar_ResetSlider status=cleaned name=vgui::RuiScrollBar::vfunc_249 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_ResetSlider(byte* self)
{
    if (Interface* slider = Slider(self))
        Invoke<void>(slider, 249, 0);
}

// @decomp va=0x140523dc0 symbol=SchemeManager_GetImageID status=cleaned name=CSchemeManager::GetImageID subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int SchemeManager_GetImageID(Interface* self, const char* name, bool hardwareFiltered)
{
    return Invoke<int>(Invoke<Interface*>(self, 7, name, hardwareFiltered), 10);
}

// @decomp va=0x140939680 symbol=RuiScrollBar_SetPaintBorderEnabled status=cleaned name=vgui::RuiScrollBar::vfunc_76 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_SetPaintBorderEnabled(byte* self, bool enabled)
{
    if (Interface* slider = Slider(self))
        Invoke<void>(slider, 76, enabled);
}

// @decomp va=0x1409396a0 symbol=RuiScrollBar_SetPaintBackgroundEnabled status=cleaned name=vgui::RuiScrollBar::vfunc_77 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_SetPaintBackgroundEnabled(byte* self, bool enabled)
{
    if (Interface* slider = Slider(self))
        Invoke<void>(slider, 77, enabled);
}

// @decomp va=0x1409396c0 symbol=RuiScrollBar_SetPaintEnabled status=cleaned name=vgui::RuiScrollBar::vfunc_78 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiScrollBar_SetPaintEnabled(byte* self, bool enabled)
{
    if (Interface* slider = Slider(self))
        Invoke<void>(slider, 78, enabled);
}

// @decomp va=0x14052c8d0 symbol=VPanelWrapper_Forward62 status=cleaned name=VPanelWrapper::vfunc_62 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_Forward62(Interface*, Interface* panel, void* first, void* second)
{
    Invoke<void>(panel, 52, first, second);
}
