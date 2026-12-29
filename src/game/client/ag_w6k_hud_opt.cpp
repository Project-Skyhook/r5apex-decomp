// Client entity HUD optional lookup bindings.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C"
{
    void* HudLookupA_1407864a0(Value*, const char*, const char*);
    void* HudLookupB_140786340(Value*, const char*, const char*);
    void SQ_PushHandle_1405a8fb0(VM*, void*);
}

static FORCEINLINE int Finish(VM* vm, int count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1407ade40 symbol=sub_1407ade40 status=cleaned name=sub_1407ade40 subsys=client_entities
DECOMP_NOINLINE int sub_1407ade40(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    void* res = HudLookupA_1407864a0(
        first.type == 0x01000001u ? nullptr : &first,
        args[2].stringObject + 0x40,
        args[3].stringObject + 0x40);
    SQ_PushHandle_1405a8fb0(vm, res);
    return Finish(vm, 1);
}

// @decomp va=0x1407adec0 symbol=sub_1407adec0 status=cleaned name=sub_1407adec0 subsys=client_entities
DECOMP_NOINLINE int sub_1407adec0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    void* res = HudLookupB_140786340(
        first.type == 0x01000001u ? nullptr : &first,
        args[2].stringObject + 0x40,
        args[3].stringObject + 0x40);
    SQ_PushHandle_1405a8fb0(vm, res);
    return Finish(vm, 1);
}

} // extern "C"
