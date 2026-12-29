// Squirrel script bindings for custom smart-ammo fraction sources and named float values.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" void SmartAmmo_SetCustomFractionSource(void*, void*, float);
extern "C" void Miles_RemoveEntityPairs_141045910(void*, void*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void EntityMethod_1410401B0(void*, const char*, float);

// @decomp va=0x1410473f0 symbol=SQ_SetCustomFractionSource status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_SetCustomFractionSource(VM* vm)
{
    const Value& time = vm->args[3];
    float seconds = time.type == 0x05000004 ? time.number : float(time.integer);
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(vm->args, &arg, &g_entityTag_1423A29D0);
    SmartAmmo_SetCustomFractionSource(first, other, seconds);
    return Finish(vm, 0);
}

// @decomp va=0x141044c70 symbol=SQ_ApplyNamedFloat status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ApplyNamedFloat(VM* vm)
{
    const Value& param = vm->args[3];
    float value = param.type == 0x05000004 ? param.number : float(param.integer);
    const char* name = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* first = CastType(vm, &arg, &g_entityTag_1423A29D0);
    EntityMethod_1410401B0(first, name + 0x40, value);
    return Finish(vm, 0);
}

// @decomp va=0x141047320 symbol=SQ_ClearCustomFractionSource status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ClearCustomFractionSource(VM* vm)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    if (!first)
        ScriptError_1408DDB70("SmartAmmo_Server_ClearCustomFractionSource: No source entity given\n");
    else
    {
        using GetWeapon = void* (*)(void*);
        void* weapon = (*static_cast<GetWeapon**>(first))[74](first);
        if (!weapon)
            ScriptError_1408DDB70("SmartAmmo_Server_ClearCustomFractionSource: Source weapon given is not a weapon\n");
        else
            Miles_RemoveEntityPairs_141045910(weapon, other);
    }
    return Finish(vm, 0);
}
