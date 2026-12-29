#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: optional-argument field appliers.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];

extern "C" void HudApply_140983FD0(void*, const float*);

// @decomp va=0x1409ba0c0 symbol=SQ_HudApply_1409BA0C0 status=cleaned name=SQ_HudApply_1409BA0C0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409BA0C0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        HudApply_140983FD0(instance, reinterpret_cast<const float*>(&args[2]) + 1);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

// @decomp va=0x1409bc0c0 symbol=SQ_HudApply_1409BC0C0 status=cleaned name=SQ_HudApply_1409BC0C0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409BC0C0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    u8 value;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = static_cast<u8*>(instance)[0xbd];
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0;
    }
    SQ_PushBool_141061CD0(vm, value);
    return Finish(vm, 1);
}

extern "C" float HudMethod_1409830E0(void*);

// @decomp va=0x1409b85b0 symbol=SQ_HudApply_1409B85B0 status=cleaned name=SQ_HudApply_1409B85B0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409B85B0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float value;
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = HudMethod_1409830E0(instance);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0.0f;
    }
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = value;
    arg.tag = 0x05000004;
    return Push(vm, arg);
}

extern "C" float HudMethod_1409851E0(void*);

// @decomp va=0x1409b9bc0 symbol=SQ_HudApply_1409B9BC0 status=cleaned name=SQ_HudApply_1409B9BC0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409B9BC0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float value;
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = HudMethod_1409851E0(instance);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0.0f;
    }
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = value;
    arg.tag = 0x05000004;
    return Push(vm, arg);
}

extern "C" float HudMethod_140985130(void*);

// @decomp va=0x1409b9ca0 symbol=SQ_HudApply_1409B9CA0 status=cleaned name=SQ_HudApply_1409B9CA0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409B9CA0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float value;
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        value = HudMethod_140985130(instance);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        value = 0.0f;
    }
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = value;
    arg.tag = 0x05000004;
    return Push(vm, arg);
}
