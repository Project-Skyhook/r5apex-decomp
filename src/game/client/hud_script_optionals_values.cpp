#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: multi-value setters, mode setters, and handle readers.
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

static FORCEINLINE u8* HudData(void* instance)
{
    return *reinterpret_cast<u8**>(static_cast<u8*>(instance) + 0x28);
}

extern "C" void HudMethod_1409802F0(void*, float, float, float, float);

// @decomp va=0x1409baa10 symbol=SQ_HudSet_1409BAA10 status=cleaned name=SQ_HudSet_1409BAA10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BAA10(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v3 = HudNumber(args[5]);
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_1409802F0(instance, v0, v1, v2, v3);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140980850(void*, float, float, float, float);

// @decomp va=0x1409bc340 symbol=SQ_HudSet_1409BC340 status=cleaned name=SQ_HudSet_1409BC340 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC340(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v3 = HudNumber(args[5]);
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_140980850(instance, v0, v1, v2, v3);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140980910(void*, float, float, float, float);

// @decomp va=0x1409bc430 symbol=SQ_HudSet_1409BC430 status=cleaned name=SQ_HudSet_1409BC430 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC430(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v3 = HudNumber(args[5]);
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_140980910(instance, v0, v1, v2, v3);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140980790(void*, float, float, float, float);

// @decomp va=0x1409bc520 symbol=SQ_HudSet_1409BC520 status=cleaned name=SQ_HudSet_1409BC520 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC520(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v3 = HudNumber(args[5]);
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_140980790(instance, v0, v1, v2, v3);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140984D60(void*, float, float);

// @decomp va=0x1409b9ec0 symbol=SQ_HudSet_1409B9EC0 status=cleaned name=SQ_HudSet_1409B9EC0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409B9EC0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_140984D60(instance, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_14097FA60(void*, float, float);

// @decomp va=0x1409bb0f0 symbol=SQ_HudSet_1409BB0F0 status=cleaned name=SQ_HudSet_1409BB0F0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BB0F0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_14097FA60(instance, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_14097FB70(void*, float, float, float);

// @decomp va=0x1409bb020 symbol=SQ_HudSet_1409BB020 status=cleaned name=SQ_HudSet_1409BB020 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BB020(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_14097FB70(instance, v0, v1, v2);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_1409809D0(void*, float, float, float);

// @decomp va=0x1409bc270 symbol=SQ_HudSet_1409BC270 status=cleaned name=SQ_HudSet_1409BC270 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC270(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_1409809D0(instance, v0, v1, v2);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140981580(void*, int, int);

// @decomp va=0x1409bbae0 symbol=SQ_HudSet_1409BBAE0 status=cleaned name=SQ_HudSet_1409BBAE0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BBAE0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int v1 = HudInteger(args[3]);
    int v0 = HudInteger(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        *reinterpret_cast<int*>(HudData(instance) + 0x13c) = v0;
        *reinterpret_cast<int*>(HudData(instance) + 0x140) = v1;
        HudMethod_140981580(instance, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140982DA0(void*, int, int);

// @decomp va=0x1409bbc70 symbol=SQ_HudSet_1409BBC70 status=cleaned name=SQ_HudSet_1409BBC70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BBC70(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int v1 = HudInteger(args[3]);
    int v0 = HudInteger(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        *reinterpret_cast<int*>(HudData(instance) + 0x144) = v0;
        *reinterpret_cast<int*>(HudData(instance) + 0x148) = v1;
        HudMethod_140982DA0(instance, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140985CB0(void*, float, float, float, int);

// @decomp va=0x1409b9160 symbol=SQ_HudSet_1409B9160 status=cleaned name=SQ_HudSet_1409B9160 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409B9160(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int v1 = HudInteger(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        HudMethod_140985CB0(instance, 1.0f, 1.0f, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void HudMethod_140985320(void*, int, int, float, int);

// @decomp va=0x1409b9220 symbol=SQ_HudSet_1409B9220 status=cleaned name=SQ_HudSet_1409B9220 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409B9220(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int v1 = HudInteger(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        auto* data = HudData(instance);
        int y = *reinterpret_cast<const volatile int*>(data + 0x140);
        int x = *reinterpret_cast<const volatile int*>(data + 0x13c);
        HudMethod_140985320(instance, x, y, v0, v1);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1409ba680 symbol=SQ_HudSet_1409BA680 status=cleaned name=SQ_HudSet_1409BA680 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BA680(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int v0 = HudInteger(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        *reinterpret_cast<float*>(HudData(instance) + 0x204) = float(v0);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1409bc610 symbol=SQ_HudSet_1409BC610 status=cleaned name=SQ_HudSet_1409BC610 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC610(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v3 = HudNumber(args[5]);
    float v2 = HudNumber(args[4]);
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        auto* values = reinterpret_cast<float*>(static_cast<u8*>(instance) + 0x100);
        values[0] = v0;
        values[1] = v1;
        values[2] = v2;
        values[3] = v3;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1409bc710 symbol=SQ_HudSet_1409BC710 status=cleaned name=SQ_HudSet_1409BC710 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BC710(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v1 = HudNumber(args[3]);
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        auto* values = reinterpret_cast<float*>(static_cast<u8*>(instance) + 0xb4);
        values[0] = v0;
        values[1] = v1;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1409bd6e0 symbol=SQ_HudSet_1409BD6E0 status=cleaned name=SQ_HudSet_1409BD6E0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSet_1409BD6E0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    float v0 = HudNumber(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        auto* values = reinterpret_cast<float*>(static_cast<u8*>(instance) + 0x160);
        values[0] = v0;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" const char g_badHudMode_141498DB8[];
extern "C" void HudReportError_1408DDB70(const char*, ...);

// @decomp va=0x1409bc7d0 symbol=SQ_HudSetMode_1409BC7D0 status=cleaned name=SQ_HudSetMode subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudSetMode_1409BC7D0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int mode = HudInteger(args[2]);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
    {
        if (u32(mode) <= 2)
            *reinterpret_cast<int*>(static_cast<u8*>(instance) + 0xb0) = mode;
        else
            HudReportError_1408DDB70(g_badHudMode_141498DB8, mode);
    }
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    }
    return Finish(vm, 0);
}

extern "C" void* HudMethod_140984920(void*, int);
extern "C" void SQ_PushHandle_1405A8FB0(VM*, void*);

// @decomp va=0x1409b9620 symbol=SQ_HudReadHandle_1409B9620 status=cleaned name=SQ_HudReadHandle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudReadHandle_1409B9620(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int index = HudInteger(args[2]);
    void* instance;
    void* result;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        result = HudMethod_140984920(instance, index);
    else
    {
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
        result = nullptr;
    }
    SQ_PushHandle_1405A8FB0(vm, result);
    return Finish(vm, 1);
}
