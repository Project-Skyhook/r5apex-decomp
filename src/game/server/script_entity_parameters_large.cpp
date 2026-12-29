// Server script bindings for entity parameter queries, value updates, and notifications.
#include "vscript/script_instance.h"

namespace ScriptEntityParameters
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Apply_140C24190(void*, void*, float, float, float, float);
extern "C" void ApplyValues_140C019E0(void*, float, float, float, float);
extern "C" float QueryVector_140C01740(void*, const void*, float, float);
extern "C" bool Resolve_140C197B0(const char*, int*);
extern "C" void SetValue_140C19690(void*, const char*, int, void*);
extern "C" void* g_system_1695075E8;
extern "C" bool QueryPair_140F924A0(void*, void*, int, int, int);
extern "C" void* Create_140C0B1F0(int, int, const void*, void*, int, int, void*);
extern "C" void PushEntity_140B38440(VM*, void*);
extern "C" void Notify_140D066A0(void*, int, void*, void*, Value*);
extern "C" void ProcessNames_140DDC1A0(void*, void*, const char*, const char*, const char*);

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

// @decomp va=0x140c85f20 symbol=SQ_QueryPair_140C85F20 status=cleaned name=SQ_QueryPair subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryPair_140C85F20(VM* vm)
{
    Value* args = vm->args;
    int z = IntArg(args[5]);
    int y = IntArg(args[4]);
    int x = IntArg(args[3]);
    Value arg = args[2];
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    SQ_PushBool_141061CD0(vm, QueryPair_140F924A0(first, second, x, y, z));
    return Finish(vm, 1);
}

// @decomp va=0x140c88a50 symbol=SQ_ApplyEntityValues_140C88A50 status=cleaned name=SQ_ApplyEntityValues_140C88A50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyEntityValues_140C88A50(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    float fourth = FloatArg(args[5]);
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140C24190(receiver, entity, first, second, third, fourth);
    return Finish(vm, 0);
}

// @decomp va=0x140c89e80 symbol=SQ_SetNamedValue_140C89E80 status=cleaned name=SQ_SetNamedValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNamedValue_140C89E80(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[2];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    const char* name = vm->args[1].stringObject;
    int id;
    if (Resolve_140C197B0(name + 0x40, &id))
        SetValue_140C19690(g_system_1695075E8, name + 0x40, id, entity);
    return Finish(vm, 0);
}

// @decomp va=0x140c8a450 symbol=SQ_CreateWithEntities_140C8A450 status=cleaned name=SQ_CreateWithEntities_140C8A450 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreateWithEntities_140C8A450(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[7];
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int high = IntArg(args[6]);
    int low = IntArg(args[5]);
    arg = args[4];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int index = IntArg(args[2]);
    int type = IntArg(args[1]);
    void* result = Create_140C0B1F0(type, index, VectorArg(args[3]), first, low, high, second);
    PushEntity_140B38440(vm, result);
    return Finish(vm, 1);
}

// @decomp va=0x140c8a560 symbol=SQ_CreateWithEntities_140C8A560 status=cleaned name=SQ_CreateWithEntities_140C8A560 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CreateWithEntities_140C8A560(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[7];
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int high = IntArg(args[6]);
    int low = IntArg(args[5]);
    arg = args[4];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int index = IntArg(args[2]);
    int type = IntArg(args[1]);
    Create_140C0B1F0(type, index, VectorArg(args[3]), first, low, high, second);
    return Finish(vm, 0);
}

// @decomp va=0x140c8cab0 symbol=SQ_ApplyEntityValues_140C8CAB0 status=cleaned name=SQ_ApplyEntityValues_140C8CAB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyEntityValues_140C8CAB0(VM* vm)
{
    Value* args = vm->args;
    float fourth = FloatArg(args[5]);
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    ApplyValues_140C019E0(entity, first, second, third, fourth);
    return Finish(vm, 0);
}

// @decomp va=0x140c8cec0 symbol=SQ_QueryVector_140C8CEC0 status=cleaned name=SQ_QueryVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryVector_140C8CEC0(VM* vm)
{
    Value* args = vm->args;
    float second = FloatArg(args[4]);
    float first = FloatArg(args[3]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000004;
    arg.number = QueryVector_140C01740(entity, VectorArg(args[2]), first, second);
    return Push(vm, arg);
}

// @decomp va=0x140d1d270 symbol=SQ_NotifyEntities_140D1D270 status=cleaned name=SQ_NotifyEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NotifyEntities_140D1D270(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    Value objects[2];
    Value& data = objects[0];
    Value& arg = objects[1];
    data = args[4];
    Value* payload = data.type == 0x01000001 ? nullptr : &data;
    arg = args[3];
    void* second = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[2];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Notify_140D066A0(receiver, IntArg(vm->args[1]), first, second, payload);
    return Finish(vm, 0);
}

// @decomp va=0x140e61100 symbol=SQ_ProcessEntityNames_140E61100 status=cleaned name=SQ_ProcessEntityNames subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ProcessEntityNames_140E61100(VM* vm)
{
    Value* args = vm->args;
    const char* c = args[5].stringObject + 0x40;
    const char* b = args[4].stringObject;
    Value arg = args[2];
    const char* a = args[3].stringObject;
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ProcessNames_140DDC1A0(first, second, a + 0x40, b + 0x40, c);
    return Finish(vm, 0);
}
