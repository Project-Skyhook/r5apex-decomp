// Client script bindings for entity parameter queries, value updates, and notifications.
#include "vscript/script_instance.h"

namespace ScriptEntityParameters
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyValues_1408744D0(void*, float, float, float, float);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

}
using namespace ScriptEntityParameters;

// @decomp va=0x1408fe170 symbol=SQ_ApplyEntityValues_1408FE170 status=cleaned name=sub_1408fe170 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ApplyEntityValues_1408FE170(VM* vm)
{
    Value* args = vm->args;
    float fourth = FloatArg(args[5]);
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    ApplyValues_1408744D0(entity, first, second, third, fourth);
    return Finish(vm, 0);
}
