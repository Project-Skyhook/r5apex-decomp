#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier1/convar_ref.h"
#include "game/client/menu_lookup.h"
#include <assert.h>

namespace
{
using ConsoleVariable::ConVar;
using ConsoleVariable::IConVar;
struct Slot { IConVar* object; ConVar* variable; };
extern "C" void ConVarRef_Init_140925080(Slot*, const char*);
extern "C" int g_Slot_14D4DCF8C;
struct Indicator
{
    struct Methods
    {
        void* reserved[38];
        void (*SetVisible)(Indicator*, bool);
    }* methods;
};
struct Settings { byte reserved[0x4a8]; u32 selectedTier; };
struct Menu
{
    byte reserved[0x410];
    Settings* settings;
    byte gap[0x98];
    Indicator* indicator;
};

static DECOMP_NOINLINE u32 Pak_GetBucketTier(u32 val)
{
    u32 limits[7] = { 2000, 2500, 0, 4000, 6000, 8000, 0xFFFFFFFFu };
    for (u32 i = 0; i < 7; ++i)
    {
        if (val < limits[i])
            return i;
    }
    return 0;
}
}

// @decomp va=0x140789430 symbol=Vram_UpdateLowSetting_140789430 status=cleaned name=Vram_UpdateLowSetting subsys=client_entities
extern "C" DECOMP_NOINLINE void Vram_UpdateLowSetting_140789430(void* object)
{
    Menu* menu = static_cast<Menu*>(FindMenu_1407861B0(object));
    assert(menu);
    int value;
    {
        Slot slots[1];
        ConVarRef_Init_140925080(slots, "gpu_vram_size_mb");
        assert(g_Slot_14D4DCF8C == 0);
        value = slots[g_Slot_14D4DCF8C].variable->value;
    }
    Indicator* indicator = menu->indicator;
    auto* methods = indicator->methods;
    const u32 tier = Pak_GetBucketTier(value);
    if (menu->settings->selectedTier > tier)
        return indicator->methods->SetVisible(indicator, true);
    else
        return PointerOps::ThroughCarry(methods)->SetVisible(indicator, false);
}
