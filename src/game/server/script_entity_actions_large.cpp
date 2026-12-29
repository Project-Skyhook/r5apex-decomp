// Squirrel bindings applying parameterized actions to server entities.
#include "vscript/script_instance.h"

namespace ScriptEntityActions
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ApplyParameters_140C618A0(void*, int, int, int, int, float, float, int);
extern "C" float EvaluateEntities_140C5DBC0(void*, void*, void*, float, int);
extern "C" int StartStatusEffect_140C33720(void*, int, float, float, float);
extern "C" void UpdateStatusEffect_140C338D0(void*, int, float, float, float);
extern "C" float QueryEntityValue_140C018D0(void*, float, float, float, float);
extern "C" float QueryEntityValue_140C017E0(void*, float, float, float, float);
extern "C" void ApplyAtPoint_140D4A0E0(int, const void*, void*, void*, float, float, float, float, float);
extern "C" void ApplyEntityEffect_140D49F00(const void*, void*, void*, float, float, float, float, int,
        float, float, int, int);
extern "C" void ApplyAtPoints_140D49C40(int, const void*, void*, void*, float, float, float, float, const void*);
extern "C" void ApplyNamedEffect_140D49AE0(const void*, void*, void*, float, float, float, float, int,
        const void*, float, int, int, const char*);
extern "C" void ApplyFromReceiver_140DC5490(void*, void*, int, const void*, int, float, int, int, void*, float);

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

// @decomp va=0x140c83e70 symbol=SQ_ApplyParameters_140C83E70 status=cleaned name=SQ_ApplyParameters_140C83E70 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyParameters_140C83E70(VM* vm)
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
    void* entity1 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    ApplyParameters_140C618A0(entity1, index2, index3, index4, index5, value6, value7, index8);
    return Finish(vm, 0);
}

// @decomp va=0x140c849a0 symbol=SQ_EvaluateEntities_140C849A0 status=cleaned name=SQ_EvaluateEntities_140C849A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EvaluateEntities_140C849A0(VM* vm)
{
    Value* args = vm->args;
    int index5 = IntArg(args[5]);
    float value4 = FloatArg(args[4]);
    Value arg = args[3];
    void* entity3 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    arg = args[2];
    void* entity2 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    arg = args[1];
    void* entity1 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = EvaluateEntities_140C5DBC0(entity1, entity2, entity3, value4, index5);
    return Push(vm, arg);
}

// @decomp va=0x140c877b0 symbol=SQ_UpdateStatusEffect_140C877B0 status=cleaned name=SQ_UpdateStatusEffect_140C877B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdateStatusEffect_140C877B0(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    UpdateStatusEffect_140C338D0(entity1, index2, value3, value4, value5);
    return Finish(vm, 0);
}

// @decomp va=0x140c87880 symbol=SQ_StartStatusEffect_140C87880 status=cleaned name=SQ_StartStatusEffect_140C87880 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StartStatusEffect_140C87880(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    int index2 = IntArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000002;
    arg.integer = StartStatusEffect_140C33720(entity1, index2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x140c8cc80 symbol=SQ_QueryEntityValue_140C8CC80 status=cleaned name=SQ_QueryEntityValue_140C8CC80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_140C8CC80(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_140C018D0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x140c8cda0 symbol=SQ_QueryEntityValue_140C8CDA0 status=cleaned name=SQ_QueryEntityValue_140C8CDA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryEntityValue_140C8CDA0(VM* vm)
{
    Value* args = vm->args;
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    Value arg = args[1];
    void* entity1 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryEntityValue_140C017E0(entity1, value2, value3, value4, value5);
    return Push(vm, arg);
}

// @decomp va=0x140e62060 symbol=SQ_ApplyAtPoint_140E62060 status=cleaned name=SQ_ApplyAtPoint_140E62060 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyAtPoint_140E62060(VM* vm)
{
    Value* args = vm->args;
    float value9 = FloatArg(args[9]);
    float value8 = FloatArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    float value5 = FloatArg(args[5]);
    Value arg = args[4];
    void* entity4 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[3];
    void* entity3 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    int index1 = IntArg(vm->args[1]);
    ApplyAtPoint_140D4A0E0(index1, VectorArg(vm->args[2]), entity3, entity4, value5, value6, value7, value8,
        value9);
    return Finish(vm, 0);
}

// @decomp va=0x140e62270 symbol=SQ_ApplyEntityEffect_140E62270 status=cleaned name=SQ_ApplyEntityEffect_140E62270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyEntityEffect_140E62270(VM* vm)
{
    Value* args = vm->args;
    int index12 = IntArg(args[12]);
    int index11 = IntArg(args[11]);
    float value10 = FloatArg(args[10]);
    float value9 = FloatArg(args[9]);
    int index8 = IntArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    Value arg = args[3];
    void* entity3 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    arg = args[2];
    void* entity2 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    const void* point1 = VectorArg(args[1]);
    ApplyEntityEffect_140D49F00(point1, entity2, entity3, value4, value5, value6, value7, index8, value9,
        value10, index11, index12);
    return Finish(vm, 0);
}

// @decomp va=0x140e62440 symbol=SQ_ApplyAtPoints_140E62440 status=cleaned name=SQ_ApplyAtPoints_140E62440 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyAtPoints_140E62440(VM* vm)
{
    Value* args = vm->args;
    float value8 = FloatArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    float value5 = FloatArg(args[5]);
    Value arg = args[4];
    void* entity4 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[3];
    void* entity3 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    int index1 = IntArg(vm->args[1]);
    ApplyAtPoints_140D49C40(index1, VectorArg(vm->args[2]), entity3, entity4, value5, value6, value7, value8,
        VectorArg(args[9]));
    return Finish(vm, 0);
}

// @decomp va=0x140e62630 symbol=SQ_ApplyNamedEffect_140E62630 status=cleaned name=SQ_ApplyNamedEffect_140E62630 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyNamedEffect_140E62630(VM* vm)
{
    Value* args = vm->args;
    const char* name13 = args[13].stringObject + 0x40;
    int index12 = IntArg(args[12]);
    int index11 = IntArg(args[11]);
    float value10 = FloatArg(args[10]);
    int index8 = IntArg(args[8]);
    float value7 = FloatArg(args[7]);
    float value6 = FloatArg(args[6]);
    float value5 = FloatArg(args[5]);
    float value4 = FloatArg(args[4]);
    Value arg = args[3];
    void* entity3 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[2];
    void* entity2 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyNamedEffect_140D49AE0(VectorArg(vm->args[1]), entity2, entity3, value4, value5, value6, value7,
        index8, VectorArg(args[9]), value10, index11, index12, name13);
    return Finish(vm, 0);
}

// @decomp va=0x140e7ade0 symbol=SQ_ApplyFromReceiver_140E7ADE0 status=cleaned name=SQ_ApplyFromReceiver_140E7ADE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyFromReceiver_140E7ADE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    float value9 = FloatArg(args[9]);
    Value arg = args[8];
    void* entity8 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int index7 = IntArg(args[7]);
    int index6 = IntArg(args[6]);
    float value5 = FloatArg(args[5]);
    int index4 = IntArg(args[4]);
    int index2 = IntArg(args[2]);
    arg = args[1];
    void* entity1 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyFromReceiver_140DC5490(receiver, entity1, index2, VectorArg(args[3]), index4, value5, index6,
        index7, entity8, value9);
    return Finish(vm, 0);
}
