#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: optional integer field appliers.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];

extern "C" void HudMethod_140982DA0(void*, int, int);

// @decomp va=0x1409b8790 symbol=SQ_HudApply_1409B8790 status=cleaned name=SQ_HudApply_1409B8790 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409B8790(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& second = args[3];
    int y = second.type == 0x05000002 ? second.integer : int(second.number);
    const Value& first = args[2];
    int x = first.type == 0x05000002 ? first.integer : int(first.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        HudMethod_140982DA0(instance, x, y);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

extern "C" void HudMethod_140981580(void*, int, int);

// @decomp va=0x1409b8a80 symbol=SQ_HudApply_1409B8A80 status=cleaned name=SQ_HudApply_1409B8A80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409B8A80(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& second = args[3];
    int y = second.type == 0x05000002 ? second.integer : int(second.number);
    const Value& first = args[2];
    int x = first.type == 0x05000002 ? first.integer : int(first.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        HudMethod_140981580(instance, x, y);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

extern "C" void HudMethod_14097FD60(void*, int, int);

// @decomp va=0x1409baec0 symbol=SQ_HudApply_1409BAEC0 status=cleaned name=SQ_HudApply_1409BAEC0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409BAEC0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& second = args[3];
    int y = second.type == 0x05000002 ? second.integer : int(second.number);
    const Value& first = args[2];
    int x = first.type == 0x05000002 ? first.integer : int(first.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        HudMethod_14097FD60(instance, x, y);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

// @decomp va=0x1409bdfe0 symbol=SQ_HudApply_1409BDFE0 status=cleaned name=SQ_HudApply_1409BDFE0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudApply_1409BDFE0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        *reinterpret_cast<int*>(static_cast<u8*>(instance) + 0xa4) = value;
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}
