// Client script test point, script test segment, script stop status effects, and related helpers.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool TestSegment_1408BA680(void*, const float*, const float*);

static FORCEINLINE const float* VectorData(const Value& value)
{
    return reinterpret_cast<const float*>(&value) + 1;
}

// @decomp va=0x1408fa200 symbol=ScriptTestSegment_1408FA200 status=cleaned name=sub_1408fa200 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptTestSegment_1408FA200(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    PushBool_141061CD0(vm, TestSegment_1408BA680(entity, VectorData(args[2]), VectorData(args[3])));
    return Finish(vm, 1);
}
