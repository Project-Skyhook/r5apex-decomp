// Squirrel bindings applying parameterized actions to client entities.
#include "vscript/script_instance.h"

namespace ScriptEntityActions
{
using namespace ScriptBinding;
extern "C" float QueryEntityValue_1408742F0(void*, float, float, float, float);
extern "C" float QueryEntityValue_1408743C0(void*, float, float, float, float);
extern "C" int StartStatusEffect_14089CD60(void*, int, float, float, float);
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyParameters_1408CE600(void*, int, int, int, int, float, float, int);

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
using namespace ScriptEntityActions;

// @decomp va=0x1408f7e20 symbol=SQ_ApplyParameters_1408F7E20 status=cleaned name=sub_1408f7e20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ApplyParameters_1408F7E20(VM* vm)
{
    Value* args = vm->args;
    int index8 = IntArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    int index5 = IntArg(args[5]);
    int index4 = IntArg(args[4]);
    int index3 = IntArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    ApplyParameters_1408CE600(entity1, index2, index3, index4, index5, value6, value7, index8);
    return Finish(vm, 0);
}

// @decomp va=0x1408fb620 symbol=SQ_StartStatusEffect_1408FB620 status=cleaned name=sub_1408fb620 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_StartStatusEffect_1408FB620(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000002;
    arg.integer = StartStatusEffect_14089CD60(entity1, index2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x1408fe340 symbol=SQ_QueryEntityValue_1408FE340 status=cleaned name=sub_1408fe340 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_1408FE340(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_1408743C0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x1408fe460 symbol=SQ_QueryEntityValue_1408FE460 status=cleaned name=sub_1408fe460 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_1408FE460(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_141F30CF0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_1408742F0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}
