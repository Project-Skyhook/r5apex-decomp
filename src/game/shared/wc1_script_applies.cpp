// Source Engine game/shared: ScriptStringIndexInstance, ScriptInstanceVector, and ScriptInstanceVectorPair helpers.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_141F30CF0;
extern "C" void ApplyStringIndexInstance_14097E680(void*, const char*, int, void*);
extern "C" void ApplyInstanceVector_1409DFB40(void*, void*, const void*);
extern "C" void ApplyInstanceVectorPair_140983D40(void*, void*, const void*, float, float);
extern "C" void ApplyInstanceVectorPair_140983CB0(void*, void*, const void*, float, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

template<class Method>
FORCEINLINE int ApplyVectorWithNumbers(VM* vm, Method method)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    float second = ReadFloat(stack[4]);
    float first = ReadFloat(stack[3]);
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    method(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4, first, second);
    return Finish(vm, 0);
}
}

// @decomp va=0x1409c2c50 symbol=ScriptStringIndexInstance_1409C2C50 status=cleaned name=ScriptStringIndexInstance subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptStringIndexInstance_1409C2C50(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value argument = vm->args[3];
    void* instance = SQ_GetInstance_141056980(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    Value* stack = vm->args;
    int index = stack[2].type == 0x05000002 ? stack[2].integer : int(stack[2].number);
    ApplyStringIndexInstance_14097E680(object, stack[1].stringObject + 0x40, index, instance);
    return Finish(vm, 0);
}

// @decomp va=0x140a1c0b0 symbol=ScriptInstanceVector_140A1C0B0 status=cleaned name=ScriptInstanceVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVector_140A1C0B0(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    ApplyInstanceVector_1409DFB40(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4);
    return Finish(vm, 0);
}

// @decomp va=0x1409c0410 symbol=ScriptInstanceVectorPair_1409C0410 status=cleaned name=ScriptInstanceVectorPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVectorPair_1409C0410(VM* vm)
{
    return ApplyVectorWithNumbers(vm, ApplyInstanceVectorPair_140983D40);
}

// @decomp va=0x1409c04d0 symbol=ScriptInstanceVectorPair_1409C04D0 status=cleaned name=ScriptInstanceVectorPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVectorPair_1409C04D0(VM* vm)
{
    return ApplyVectorWithNumbers(vm, ApplyInstanceVectorPair_140983CB0);
}
