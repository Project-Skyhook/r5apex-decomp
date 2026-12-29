#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: optional-argument invoke wrappers.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];

static FORCEINLINE float HudNumber(const Value& arg)
{
    return arg.type == 0x05000004 ? arg.number : float(arg.integer);
}

static FORCEINLINE int HudInteger(const Value& arg)
{
    return arg.type == 0x05000002 ? arg.integer : int(arg.number);
}

extern "C" void HudMethod_140987CE0(void*, int, int, int);

// @decomp va=0x1409b7090 symbol=SQ_HudInvoke_1409B7090 status=cleaned name=SQ_HudInvoke_1409B7090 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409B7090(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int third = HudInteger(args[4]);
    int second = HudInteger(args[3]);
    int first = HudInteger(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        HudMethod_140987CE0(instance, first, second, third);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_1409814A0(Value*, float, float);

// @decomp va=0x1409bb240 symbol=SQ_HudInvoke_1409BB240 status=cleaned name=SQ_HudInvoke_1409BB240 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409BB240(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float second = HudNumber(args[3]);
    float first = HudNumber(args[2]);
    Value* target = arg.type == 0x01000001 ? nullptr : &arg;
    HudMethod_1409814A0(target, first, second);
    return Finish(vm, 0);
}

extern "C" void HudMethod_1409866B0(void*, const char*, float);

// @decomp va=0x1409bbbb0 symbol=SQ_HudInvoke_1409BBBB0 status=cleaned name=SQ_HudInvoke_1409BBBB0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudInvoke_1409BBBB0(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    float number = HudNumber(args[3]);
    const char* text = args[2].stringObject;
    Value* target = arg.type == 0x01000001 ? nullptr : &arg;
    void* instance;
    if (target && (instance = CastType(vm, target, &g_hudElementType_142337A70)))
        HudMethod_1409866B0(instance, text + 0x40, number);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}
