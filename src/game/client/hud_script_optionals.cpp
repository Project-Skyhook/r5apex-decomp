#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: optional int, float, pair, and string arguments.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" void SQ_PushHandle_1405A8FB0(VM*, void*);

static FORCEINLINE int Finish(VM* vm, int count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

namespace
{
static FORCEINLINE int ApplyInteger(VM* vm, const Value* __restrict args, void (*apply)(Value*, int))
{
    Value first = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    apply(first.type == 0x01000001 ? nullptr : &first, value);
    return Finish(vm, 0);
}
}

extern "C" void HudApply_140987D80(Value*, int);

// @decomp va=0x1409b7010 symbol=HudOptionalInteger_1409B7010 status=cleaned name=HudOptionalInteger_1409B7010 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B7010(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140987D80);
}

extern "C" void HudApply_140987340(Value*, int);

// @decomp va=0x1409b7810 symbol=HudOptionalInteger_1409B7810 status=cleaned name=HudOptionalInteger_1409B7810 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B7810(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140987340);
}

extern "C" void HudApply_140983A00(Value*, int);

// @decomp va=0x1409b7c90 symbol=HudOptionalInteger_1409B7C90 status=cleaned name=HudOptionalInteger_1409B7C90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B7C90(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140983A00);
}

extern "C" void HudApply_140983480(Value*, int);

// @decomp va=0x1409b8160 symbol=HudOptionalInteger_1409B8160 status=cleaned name=HudOptionalInteger_1409B8160 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B8160(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140983480);
}

extern "C" void HudApply_140982F00(Value*, int);

// @decomp va=0x1409b8690 symbol=HudOptionalInteger_1409B8690 status=cleaned name=HudOptionalInteger_1409B8690 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B8690(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140982F00);
}

extern "C" void HudApply_140982E50(Value*, int);

// @decomp va=0x1409b8710 symbol=HudOptionalInteger_1409B8710 status=cleaned name=HudOptionalInteger_1409B8710 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B8710(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140982E50);
}

extern "C" void HudApply_140981B30(Value*, int);

// @decomp va=0x1409b8a00 symbol=HudOptionalInteger_1409B8A00 status=cleaned name=HudOptionalInteger_1409B8A00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409B8A00(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140981B30);
}

extern "C" void HudApply_140981FD0(Value*, int);

// @decomp va=0x1409ba470 symbol=HudOptionalInteger_1409BA470 status=cleaned name=HudOptionalInteger_1409BA470 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409BA470(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140981FD0);
}

extern "C" void HudApply_140981CE0(Value*, int);

// @decomp va=0x1409bb370 symbol=HudOptionalInteger_1409BB370 status=cleaned name=HudOptionalInteger_1409BB370 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalInteger_1409BB370(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyInteger(vm, args, HudApply_140981CE0);
}
namespace
{
static FORCEINLINE int ApplyFloat(VM* vm, const Value* __restrict args, void (*apply)(Value*, float))
{
    Value first = args[1];
    const Value& index = args[2];
    float value = index.type == 0x05000004 ? index.number : float(index.integer);
    apply(first.type == 0x01000001 ? nullptr : &first, value);
    return Finish(vm, 0);
}
}

extern "C" void HudApply_140983840(Value*, float);

// @decomp va=0x1409b7e40 symbol=HudOptionalFloat_1409B7E40 status=cleaned name=HudOptionalFloat_1409B7E40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalFloat_1409B7E40(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloat(vm, args, HudApply_140983840);
}

extern "C" void HudApply_1409837A0(Value*, float);

// @decomp va=0x1409b7ed0 symbol=HudOptionalFloat_1409B7ED0 status=cleaned name=HudOptionalFloat_1409B7ED0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalFloat_1409B7ED0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloat(vm, args, HudApply_1409837A0);
}

extern "C" void HudApply_140983700(Value*, float);

// @decomp va=0x1409b7f60 symbol=HudOptionalFloat_1409B7F60 status=cleaned name=HudOptionalFloat_1409B7F60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalFloat_1409B7F60(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloat(vm, args, HudApply_140983700);
}

extern "C" void HudApply_140981420(Value*, float);

// @decomp va=0x1409bb2e0 symbol=HudOptionalFloat_1409BB2E0 status=cleaned name=HudOptionalFloat_1409BB2E0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalFloat_1409BB2E0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloat(vm, args, HudApply_140981420);
}
namespace
{
static FORCEINLINE int ApplyPair(VM* vm, const Value* __restrict args, void (*apply)(Value*, Value*))
{
    Value first;
    Value second = args[2];
    first = args[1];
    apply(first.type == 0x01000001 ? nullptr : &first, second.type == 0x01000001 ? nullptr : &second);
    return Finish(vm, 0);
}
}

extern "C" void HudApply_140987E10(Value*, Value*);

// @decomp va=0x1409b6f80 symbol=HudOptionalPair_1409B6F80 status=cleaned name=HudOptionalPair_1409B6F80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409B6F80(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_140987E10);
}

extern "C" void HudApply_140986B30(Value*, Value*);

// @decomp va=0x1409b7910 symbol=HudOptionalPair_1409B7910 status=cleaned name=HudOptionalPair_1409B7910 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409B7910(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_140986B30);
}

extern "C" void HudApply_1409822E0(Value*, Value*);

// @decomp va=0x1409bbd40 symbol=HudOptionalPair_1409BBD40 status=cleaned name=HudOptionalPair_1409BBD40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409BBD40(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_1409822E0);
}

extern "C" void HudApply_140982230(Value*, Value*);

// @decomp va=0x1409bbdd0 symbol=HudOptionalPair_1409BBDD0 status=cleaned name=HudOptionalPair_1409BBDD0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409BBDD0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_140982230);
}

extern "C" void HudApply_140982180(Value*, Value*);

// @decomp va=0x1409bbe60 symbol=HudOptionalPair_1409BBE60 status=cleaned name=HudOptionalPair_1409BBE60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409BBE60(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_140982180);
}

extern "C" void HudApply_1409820D0(Value*, Value*);

// @decomp va=0x1409bbef0 symbol=HudOptionalPair_1409BBEF0 status=cleaned name=HudOptionalPair_1409BBEF0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalPair_1409BBEF0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyPair(vm, args, HudApply_1409820D0);
}

extern "C" bool HudApply_14098DEA0(Value*, const char*);

// @decomp va=0x1409b7b90 symbol=HudOptional_1409B7B90 status=cleaned name=HudOptional_1409B7B90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptional_1409B7B90(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    const char* name = args[2].stringObject + 0x40;
    SQ_PushBool_141061CD0(vm, HudApply_14098DEA0(first.type == 0x01000001 ? nullptr : &first, name));
    return Finish(vm, 1);
}

extern "C" void* HudApply_14098DDC0(Value*, const char*);

// @decomp va=0x1409b7c10 symbol=HudOptional_1409B7C10 status=cleaned name=HudOptional_1409B7C10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptional_1409B7C10(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    const char* name = args[2].stringObject + 0x40;
    SQ_PushHandle_1405A8FB0(vm, HudApply_14098DDC0(first.type == 0x01000001 ? nullptr : &first, name));
    return Finish(vm, 1);
}

extern "C" void HudApply_140983950(Value*, const char*);

// @decomp va=0x1409b7d10 symbol=HudOptionalString_1409B7D10 status=cleaned name=HudOptionalString_1409B7D10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalString_1409B7D10(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_140983950(target, text + 0x40);
    return Finish(vm, 0);
}

extern "C" void HudApply_1409835F0(Value*, const char*);

// @decomp va=0x1409b8060 symbol=HudOptionalString_1409B8060 status=cleaned name=HudOptionalString_1409B8060 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalString_1409B8060(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_1409835F0(target, text + 0x40);
    return Finish(vm, 0);
}

extern "C" void HudApply_140981190(Value*, const char*);

// @decomp va=0x1409b9060 symbol=HudOptionalString_1409B9060 status=cleaned name=HudOptionalString_1409B9060 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalString_1409B9060(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_140981190(target, text + 0x40);
    return Finish(vm, 0);
}

extern "C" void HudApply_140986870(Value*, const char*);

// @decomp va=0x1409b90e0 symbol=HudOptionalString_1409B90E0 status=cleaned name=HudOptionalString_1409B90E0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudOptionalString_1409B90E0(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_140986870(target, text + 0x40);
    return Finish(vm, 0);
}
