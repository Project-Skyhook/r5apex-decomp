// Shared weapons: script binding testing entity instances with a float argument.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_1423A29D0;
extern "C" bool TestInstancePair_140FA2300(void*, void*, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}
}

// @decomp va=0x140fe3290 symbol=ScriptTestInstancesWithFloat_140FE3290 status=cleaned name=ScriptTestInstancesWithFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTestInstancesWithFloat_140FE3290(VM* vm)
{
    float value = ReadFloat(vm->args[3]);
    Value argument = vm->args[2];
    void* second = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    argument = vm->args[1];
    void* first = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    SQ_PushBool_141061CD0(vm, TestInstancePair_140FA2300(first, second, value));
    return Finish(vm, 1);
}
