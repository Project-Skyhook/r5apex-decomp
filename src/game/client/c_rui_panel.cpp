// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct MapEntryMsg { u8 pad[0x28]; void* base; void* (*factory)(); };
struct MapEntryAnim { u8 pad[0x20]; void* base; void* (*factory)(); };
struct MapEntryVar { u8 pad[0x28]; void* base; u8 pad30[0x40]; void* (*factory)(); };
extern "C"
{
    void* GetMsgMap_1404D4770();
    MapEntryMsg* FindMsg_1404D4190(void*, const char*);
    void* GetAnimMap_140489E10();
    MapEntryAnim* FindAnim_140489AF0(void*, const char*);
    void* GetVarMap_1404D4800();
    MapEntryVar* FindVar_1404D4540(void*, const char*);
    void Panel_Ctor_1404C1920(u8*);
    extern u8 g_vtbl_141484080[];
    void* CreateRuiPanel_14092E780();
    extern bool g_RuiPanelMsgInit_1696E99E5;
    extern bool g_RuiPanelAnimInit_1696E98A0;
    extern bool g_RuiPanelVarInit_1696E99E4;
}
}

static FORCEINLINE void AddPanelFlags(u8* self, u32 mask)
{
    auto* target = reinterpret_cast<u32*>(self + 0x98);
    *target |= mask;
}

// @decomp va=0x140938950 symbol=RuiPanel_Ctor_938950 status=cleaned name=RuiPanel::RuiPanel subsys=client_entities
extern "C" DECOMP_NOINLINE u8* RuiPanel_Ctor_938950(u8* self)
{
    Panel_Ctor_1404C1920(self);
    *reinterpret_cast<void**>(self) = g_vtbl_141484080;
    if (!g_RuiPanelMsgInit_1696E99E5)
    {
        g_RuiPanelMsgInit_1696E99E5 = true;
        MapEntryMsg* e = FindMsg_1404D4190(GetMsgMap_1404D4770(), "RuiPanel");
        e->factory = CreateRuiPanel_14092E780;
        e->base = FindMsg_1404D4190(GetMsgMap_1404D4770(), "vgui::Panel");
    }
    if (!g_RuiPanelAnimInit_1696E98A0)
    {
        g_RuiPanelAnimInit_1696E98A0 = true;
        MapEntryAnim* e = FindAnim_140489AF0(GetAnimMap_140489E10(), "RuiPanel");
        e->factory = CreateRuiPanel_14092E780;
        e->base = FindAnim_140489AF0(GetAnimMap_140489E10(), "vgui::Panel");
    }
    if (!g_RuiPanelVarInit_1696E99E4)
    {
        g_RuiPanelVarInit_1696E99E4 = true;
        MapEntryVar* e = FindVar_1404D4540(GetVarMap_1404D4800(), "RuiPanel");
        e->factory = CreateRuiPanel_14092E780;
        e->base = FindVar_1404D4540(GetVarMap_1404D4800(), "vgui::Panel");
    }
    *reinterpret_cast<s32*>(self + 0x284) = 0;
    *reinterpret_cast<u64*>(self + 0x288) = 0;
    self[0x300] = 0;
    *reinterpret_cast<s32*>(self + 0x280) = -1;
    AddPanelFlags(self, 0x8000u);
    return self;
}
