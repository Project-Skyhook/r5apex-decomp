// Source Engine game/shared: ScriptApplyInstancePairFlag and ScriptTestInstancesWithFloat helpers.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_141F30CF0;
extern "C" void* g_ScriptService_1693C2A48;
extern "C" void ApplyScriptService_140976650(void*, void*, float, float, bool);
extern "C" bool TestInstancePair_1409DA250(void*, void*, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}
}

// @decomp va=0x1409c3d90 symbol=ScriptApplyInstancePairFlag_1409C3D90 status=cleaned name=ScriptApplyInstancePairFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyInstancePairFlag_1409C3D90(VM* vm)
{
    Value* stack = vm->args;
    int flag = stack[4].integer;
    float second = ReadFloat(stack[3]);
    float first = ReadFloat(stack[2]);
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    if (instance && g_ScriptService_1693C2A48)
        ApplyScriptService_140976650(g_ScriptService_1693C2A48, instance, first, second, flag != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140a1d300 symbol=ScriptTestInstancesWithFloat_140A1D300 status=cleaned name=ScriptTestInstancesWithFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTestInstancesWithFloat_140A1D300(VM* vm)
{
    float value = ReadFloat(vm->args[3]);
    Value argument = vm->args[2];
    void* second = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    argument = vm->args[1];
    void* first = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    SQ_PushBool_141061CD0(vm, TestInstancePair_1409DA250(first, second, value));
    return Finish(vm, 1);
}
