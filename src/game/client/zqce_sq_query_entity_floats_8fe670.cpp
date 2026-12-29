// Client script bindings forwarding entity and sound target arguments.
#include "vscript/script_instance.h"

namespace ScriptEntityArgs
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;

extern "C" bool Query_140871F30(void*, float, float, float);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

}
using namespace ScriptEntityArgs;

// @decomp va=0x1408fe670 symbol=SQ_QueryEntityFloats_1408FE670 status=cleaned name=sub_1408fe670 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityFloats_1408FE670(VM* vm)
{
    Value* args = vm->args;
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    SQ_PushBool_141061CD0(vm, Query_140871F30(entity, first, second, third));
    return Finish(vm, 1);
}
