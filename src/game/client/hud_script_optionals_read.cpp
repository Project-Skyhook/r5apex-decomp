#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: optional-argument reader invoke wrappers.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];

// @decomp va=0x1409ba5a0 symbol=SQ_HudInvoke_1409BA5A0 status=cleaned name=SQ_HudInvoke_1409BA5A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409BA5A0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    int value;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = int(*reinterpret_cast<float*>(*reinterpret_cast<u8**>(static_cast<u8*>(instance) + 0x28) + 0x204));
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0;
    }
    arg.object = nullptr;
    arg.integer = value;
    arg.tag = 0x05000002;
    return Push(vm, arg);
}

// @decomp va=0x1409bb4a0 symbol=SQ_HudInvoke_1409BB4A0 status=cleaned name=SQ_HudInvoke_1409BB4A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409BB4A0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    int value;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = static_cast<u8*>(instance)[0x137];
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0;
    }
    arg.object = nullptr;
    arg.integer = value;
    arg.tag = 0x05000002;
    return Push(vm, arg);
}

// @decomp va=0x1409bdf10 symbol=SQ_HudInvoke_1409BDF10 status=cleaned name=SQ_HudInvoke_1409BDF10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409BDF10(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    int value;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = *reinterpret_cast<int*>(static_cast<u8*>(instance) + 0xa4);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0;
    }
    arg.object = nullptr;
    arg.integer = value;
    arg.tag = 0x05000002;
    return Push(vm, arg);
}
