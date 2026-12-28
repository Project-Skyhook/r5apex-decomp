// @decomp-flags /GA /std:c++20
#include "tier1/panel_map_cache.h"

// @decomp va=0x1402818f0 symbol=Panel_GetMessageMap_1402818F0 status=cleaned name=shared_vfunc_2818f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Panel_GetMessageMap_1402818F0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "Panel");
}

// @decomp va=0x140281980 symbol=Panel_GetKeyBindingMap_140281980 status=cleaned name=shared_vfunc_281980 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Panel_GetKeyBindingMap_140281980(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "Panel");
}

// @decomp va=0x140281aa0 symbol=CheckButton_GetMessageMap_140281AA0 status=cleaned name=CConVarCheckButton::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CheckButton_GetMessageMap_140281AA0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "CheckButton");
}

// @decomp va=0x140281b30 symbol=CheckButton_GetKeyBindingMap_140281B30 status=cleaned name=CConVarCheckButton::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CheckButton_GetKeyBindingMap_140281B30(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "CheckButton");
}

// @decomp va=0x140281bc0 symbol=EditablePanel_GetMessageMap_140281BC0 status=cleaned name=shared_vfunc_281bc0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* EditablePanel_GetMessageMap_140281BC0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "EditablePanel");
}

// @decomp va=0x140281c50 symbol=EditablePanel_GetKeyBindingMap_140281C50 status=cleaned name=shared_vfunc_281c50 subsys=engine_core
extern "C" DECOMP_NOINLINE void* EditablePanel_GetKeyBindingMap_140281C50(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "EditablePanel");
}

// @decomp va=0x140281cd0 symbol=TreeView_GetMessageMap_140281CD0 status=cleaned name=CVGuiTree::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void* TreeView_GetMessageMap_140281CD0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "TreeView");
}

// @decomp va=0x140281d60 symbol=TreeView_GetKeyBindingMap_140281D60 status=cleaned name=CVGuiTree::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void* TreeView_GetKeyBindingMap_140281D60(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "TreeView");
}

// @decomp va=0x140286bf0 symbol=CDrawTreeFrame_GetMessageMap_140286BF0 status=cleaned name=CDrawTreeFrame::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDrawTreeFrame_GetMessageMap_140286BF0(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::Message(guard, cache, "CDrawTreeFrame");
}

// @decomp va=0x140286c80 symbol=CDrawTreeFrame_GetKeyBindingMap_140286C80 status=cleaned name=CDrawTreeFrame::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDrawTreeFrame_GetKeyBindingMap_140286C80(void*)
{
    static int guard;
    static void* cache;
    return PanelMaps::KeyBinding(guard, cache, "CDrawTreeFrame");
}
