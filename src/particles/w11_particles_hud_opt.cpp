// Side A particles: script optional parameter binding wrappers

#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

static FORCEINLINE int FinishW11(VM* vm, int count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int ApplyFloatW11(VM* vm, const Value* __restrict args, void (*apply)(Value*, float))
{
    Value first = args[1];
    const Value& index = args[2];
    float value = index.type == 0x05000004 ? index.number : float(index.integer);
    apply(first.type == 0x01000001 ? nullptr : &first, value);
    return FinishW11(vm, 0);
}

extern "C" void HudApply_140bb35f0(Value*, float);
extern "C" void HudApply_140bb33f0(Value*, float);
extern "C" void HudApply_140bb3920(Value*, const char*);

// @decomp va=0x140bc47b0 symbol=ScriptOptionalFloat_140bc47b0 status=cleaned name=sub_140bc47b0 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalFloat_140bc47b0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloatW11(vm, args, HudApply_140bb35f0);
}

// @decomp va=0x140bc4b40 symbol=ScriptOptionalFloat_140bc4b40 status=cleaned name=sub_140bc4b40 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalFloat_140bc4b40(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloatW11(vm, args, HudApply_140bb33f0);
}

// @decomp va=0x140bc4840 symbol=ScriptOptionalString_140bc4840 status=cleaned name=sub_140bc4840 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalString_140bc4840(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_140bb3920(target, text + 0x40);
    return FinishW11(vm, 0);
}
