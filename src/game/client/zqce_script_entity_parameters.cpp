// Client script bindings for entity parameter queries, value updates, and notifications.
#include "vscript/script_instance.h"

namespace ScriptEntityParameters
{
using namespace ScriptBinding;
extern "C" float QueryVector_140874250(void*, const void*, float, float);
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" bool QueryPair_1409C8040(void*, void*, int, int, int);

static FORCEINLINE float FloatArg(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

static FORCEINLINE int IntArg(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

static FORCEINLINE const void* VectorArg(const Value& value)
{
    return reinterpret_cast<const u8*>(&value) + 4;
}
}
using namespace ScriptEntityParameters;

// @decomp va=0x1408f93a0 symbol=SQ_QueryPair_1408F93A0 status=cleaned name=sub_1408f93a0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryPair_1408F93A0(VM* vm)
{
    Value* args = vm->args;
    int z = IntArg(args[5]);
    int y = IntArg(args[4]);
    int x = IntArg(args[3]);
    Value arg = args[2];
    void* second = CastType(vm, &arg, &g_entityClass_141F30CF0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    SQ_PushBool_141061CD0(vm, QueryPair_1409C8040(first, second, x, y, z));
    return Finish(vm, 1);
}

// @decomp va=0x1408fe580 symbol=SQ_QueryVector_1408FE580 status=cleaned name=sub_1408fe580 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryVector_1408FE580(VM* vm)
{
    Value* args = vm->args;
    float second = FloatArg(args[4]);
    float first = FloatArg(args[3]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryVector_140874250(entity, VectorArg(args[2]), first, second);
    return Push(vm, arg);
}
