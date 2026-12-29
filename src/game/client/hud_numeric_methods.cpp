#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: HUD element integer and float setters.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" const SQTypeTag g_hudElementType_142337A70;
extern "C" const char g_invalidHudElement_141499160[];

template<class Method>
static FORCEINLINE int SetHudInteger(VM* vm, Method method)
{
    Value arg = vm->args[1];
    const Value& arg2 = vm->args[2];
    int value = arg2.type == 0x05000002 ? arg2.integer : int(arg2.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        method(instance, value);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int SetHudFloat(VM* vm, Method method)
{
    Value arg = vm->args[1];
    const Value& arg2 = vm->args[2];
    float value = arg2.type == 0x05000004 ? arg2.number : float(arg2.integer);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_hudElementType_142337A70)))
        method(instance, value);
    else
        SQ_ReportError_1408DDB70(g_invalidHudElement_141499160);
    return Finish(vm, 0);
}

extern "C" void HudElement_Set_140987C30(void*, int);

// @decomp va=0x1409b7160 symbol=SQ_SetHudInteger_1409B7160 status=cleaned name=SQ_SetHudInteger_1409B7160 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409B7160(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140987C30);
}

extern "C" void HudElement_Set_140982A60(void*, int);

// @decomp va=0x1409ba720 symbol=SQ_SetHudInteger_1409BA720 status=cleaned name=SQ_SetHudInteger_1409BA720 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BA720(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140982A60);
}

extern "C" void HudElement_Set_140980540(void*, int);

// @decomp va=0x1409ba8d0 symbol=SQ_SetHudInteger_1409BA8D0 status=cleaned name=SQ_SetHudInteger_1409BA8D0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BA8D0(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140980540);
}

extern "C" void HudElement_Set_140980400(void*, int);

// @decomp va=0x1409ba970 symbol=SQ_SetHudInteger_1409BA970 status=cleaned name=SQ_SetHudInteger_1409BA970 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BA970(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140980400);
}

extern "C" void HudElement_Set_140980110(void*, int);

// @decomp va=0x1409baba0 symbol=SQ_SetHudInteger_1409BABA0 status=cleaned name=SQ_SetHudInteger_1409BABA0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BABA0(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140980110);
}

extern "C" void HudElement_Set_140980070(void*, int);

// @decomp va=0x1409bac40 symbol=SQ_SetHudInteger_1409BAC40 status=cleaned name=SQ_SetHudInteger_1409BAC40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BAC40(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140980070);
}

extern "C" void HudElement_Set_14097FFD0(void*, int);

// @decomp va=0x1409bace0 symbol=SQ_SetHudInteger_1409BACE0 status=cleaned name=SQ_SetHudInteger_1409BACE0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BACE0(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_14097FFD0);
}

extern "C" void HudElement_Set_14097FEF0(void*, int);

// @decomp va=0x1409bad80 symbol=SQ_SetHudInteger_1409BAD80 status=cleaned name=SQ_SetHudInteger_1409BAD80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BAD80(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_14097FEF0);
}

extern "C" void HudElement_Set_14097FE10(void*, int);

// @decomp va=0x1409bae20 symbol=SQ_SetHudInteger_1409BAE20 status=cleaned name=SQ_SetHudInteger_1409BAE20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BAE20(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_14097FE10);
}

extern "C" void HudElement_Set_140981C40(void*, int);

// @decomp va=0x1409bb760 symbol=SQ_SetHudInteger_1409BB760 status=cleaned name=SQ_SetHudInteger_1409BB760 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BB760(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140981C40);
}

extern "C" void HudElement_Set_140981A90(void*, int);

// @decomp va=0x1409bb800 symbol=SQ_SetHudInteger_1409BB800 status=cleaned name=SQ_SetHudInteger_1409BB800 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BB800(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_140981A90);
}

extern "C" void HudElement_Set_1409819B0(void*, int);

// @decomp va=0x1409bb8a0 symbol=SQ_SetHudInteger_1409BB8A0 status=cleaned name=SQ_SetHudInteger_1409BB8A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BB8A0(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_1409819B0);
}

extern "C" void HudElement_Set_1409818D0(void*, int);

// @decomp va=0x1409bb940 symbol=SQ_SetHudInteger_1409BB940 status=cleaned name=SQ_SetHudInteger_1409BB940 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudInteger_1409BB940(VM* vm)
{
    return SetHudInteger(vm, HudElement_Set_1409818D0);
}

extern "C" void HudElement_Set_140982FF0(void*, float);

// @decomp va=0x1409b8510 symbol=SQ_SetHudFloat_1409B8510 status=cleaned name=SQ_SetHudFloat_1409B8510 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudFloat_1409B8510(VM* vm)
{
    return SetHudFloat(vm, HudElement_Set_140982FF0);
}

extern "C" void HudElement_Set_140985030(void*, float);

// @decomp va=0x1409b9d80 symbol=SQ_SetHudFloat_1409B9D80 status=cleaned name=SQ_SetHudFloat_1409B9D80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudFloat_1409B9D80(VM* vm)
{
    return SetHudFloat(vm, HudElement_Set_140985030);
}

extern "C" void HudElement_Set_140984EE0(void*, float);

// @decomp va=0x1409b9e20 symbol=SQ_SetHudFloat_1409B9E20 status=cleaned name=SQ_SetHudFloat_1409B9E20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudFloat_1409B9E20(VM* vm)
{
    return SetHudFloat(vm, HudElement_Set_140984EE0);
}

extern "C" void HudElement_Set_1409804A0(void*, float);

// @decomp va=0x1409ba830 symbol=SQ_SetHudFloat_1409BA830 status=cleaned name=SQ_SetHudFloat_1409BA830 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudFloat_1409BA830(VM* vm)
{
    return SetHudFloat(vm, HudElement_Set_1409804A0);
}

extern "C" void HudElement_Set_14097F9B0(void*, float);

// @decomp va=0x1409bb1a0 symbol=SQ_SetHudFloat_1409BB1A0 status=cleaned name=SQ_SetHudFloat_1409BB1A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_SetHudFloat_1409BB1A0(VM* vm)
{
    return SetHudFloat(vm, HudElement_Set_14097F9B0);
}
