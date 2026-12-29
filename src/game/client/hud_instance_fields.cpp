#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: HUD element instance field accessors.
// ---------------------------------------------------------------------------

extern "C" const char g_invalidHudElement_141499160[];
extern "C" const u8 g_instanceType_142337A70;

// @decomp va=0x1409bc880 symbol=SQ_HudElement_1409BC880 status=cleaned name=SQ_HudElement_1409BC880 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudElement_1409BC880(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIntField(vm, &g_instanceType_142337A70, g_invalidHudElement_141499160, 0x28, 0x140);
}

// @decomp va=0x1409bc960 symbol=SQ_HudElement_1409BC960 status=cleaned name=SQ_HudElement_1409BC960 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudElement_1409BC960(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIntField(vm, &g_instanceType_142337A70, g_invalidHudElement_141499160, 0x28, 0x13c);
}

// @decomp va=0x1409bcd80 symbol=SQ_HudElement_1409BCD80 status=cleaned name=SQ_HudElement_1409BCD80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudElement_1409BCD80(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIntField(vm, &g_instanceType_142337A70, g_invalidHudElement_141499160, 0x28, 0x148);
}

// @decomp va=0x1409bce60 symbol=SQ_HudElement_1409BCE60 status=cleaned name=SQ_HudElement_1409BCE60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudElement_1409BCE60(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIntField(vm, &g_instanceType_142337A70, g_invalidHudElement_141499160, 0x28, 0x144);
}
