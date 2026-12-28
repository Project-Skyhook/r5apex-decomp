// @decomp-flags /GA /std:c++20
#include "tier1/panel_map_cache.h"

// @decomp va=0x140a23c50 symbol=ScriptMenu_GetMessageMap_140A23C50 status=cleaned name=ScriptMenu::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ScriptMenu_GetMessageMap_140A23C50(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "ScriptMenu");
}

// @decomp va=0x140a23ce0 symbol=ScriptMenu_GetKeyBindingMap_140A23CE0 status=cleaned name=ScriptMenu::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ScriptMenu_GetKeyBindingMap_140A23CE0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "ScriptMenu");
}

// @decomp va=0x140a6bb90 symbol=CBaseViewport_GetMessageMap_140A6BB90 status=cleaned name=CBaseViewport::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CBaseViewport_GetMessageMap_140A6BB90(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "CBaseViewport");
}

// @decomp va=0x140a6bc20 symbol=CBaseViewport_GetKeyBindingMap_140A6BC20 status=cleaned name=CBaseViewport::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CBaseViewport_GetKeyBindingMap_140A6BC20(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "CBaseViewport");
}

// @decomp va=0x140a6dd50 symbol=CIconPanel_GetMessageMap_140A6DD50 status=cleaned name=CIconPanel::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CIconPanel_GetMessageMap_140A6DD50(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "CIconPanel");
}

// @decomp va=0x140a6dde0 symbol=CIconPanel_GetKeyBindingMap_140A6DDE0 status=cleaned name=CIconPanel::vfunc_36 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CIconPanel_GetKeyBindingMap_140A6DDE0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "CIconPanel");
}
