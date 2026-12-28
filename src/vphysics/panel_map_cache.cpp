// @decomp-flags /GA /std:c++20
#include "tier1/panel_map_cache.h"

// @decomp va=0x1405b2b60 symbol=GamepadCurvePanel_GetMessageMap_1405B2B60 status=cleaned name=GamepadCurvePanel::vfunc_34 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadCurvePanel_GetMessageMap_1405B2B60(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "GamepadCurvePanel");
}

// @decomp va=0x1405b2bf0 symbol=GamepadCurvePanel_GetKeyBindingMap_1405B2BF0 status=cleaned name=GamepadCurvePanel::vfunc_36 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadCurvePanel_GetKeyBindingMap_1405B2BF0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "GamepadCurvePanel");
}

// @decomp va=0x1405b3390 symbol=GamepadDeadzonesPanel_GetMessageMap_1405B3390 status=cleaned name=GamepadDeadzonesPanel::vfunc_34 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadDeadzonesPanel_GetMessageMap_1405B3390(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "GamepadDeadzonesPanel");
}

// @decomp va=0x1405b3420 symbol=GamepadDeadzonesPanel_GetKeyBindingMap_1405B3420 status=cleaned name=GamepadDeadzonesPanel::vfunc_36 subsys=physics
extern "C" DECOMP_NOINLINE void* GamepadDeadzonesPanel_GetKeyBindingMap_1405B3420(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "GamepadDeadzonesPanel");
}

// @decomp va=0x1405b91d0 symbol=ClientModeShared_GetMessageMap_1405B91D0 status=cleaned name=ClientModeShared::GetMessageMap subsys=physics
extern "C" DECOMP_NOINLINE void* ClientModeShared_GetMessageMap_1405B91D0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "ClientModeShared");
}

// @decomp va=0x1405b9260 symbol=ClientModeShared_GetKeyBindingMap_1405B9260 status=cleaned name=ClientModeShared::GetKBMap subsys=physics
extern "C" DECOMP_NOINLINE void* ClientModeShared_GetKeyBindingMap_1405B9260(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "ClientModeShared");
}
