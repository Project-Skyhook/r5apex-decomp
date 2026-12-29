// @decomp-flags /Od /GA
// vgui::TextEntry message and animation map accessors
#include "tier0/platform.h"

extern "C" const char TextEntry_14136E218[];
extern "C" void* Panel_LookupMessageMap(const char*);
extern "C" void* Panel_LookupAnimationMap_1404D4860(const char*);

// @decomp va=0x1404ee100 symbol=TextEntry_MessageMap status=cleaned name=vgui::TextEntry::vfunc_34 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* TextEntry_MessageMap(void*)
{
    static void* map = Panel_LookupMessageMap(TextEntry_14136E218);
    return map;
}

// @decomp va=0x1404ee290 symbol=TextEntry_AnimationMap status=cleaned name=vgui::TextEntry::vfunc_36 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* TextEntry_AnimationMap(void*)
{
    static void* map = Panel_LookupAnimationMap_1404D4860(TextEntry_14136E218);
    return map;
}
