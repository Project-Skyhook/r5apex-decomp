// Server script bindings testing AI types, querying by name, and notifying at points.
#include "vscript/script_instance.h"

namespace ScriptEntityTests
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" int QueryByName_140D0B8B0(void*, float, float, float, const char*, void*);

extern "C" void Notify_140E87FD0(void*, int, void*, void*, Value*, const void*, const void*, const void*);
extern "C" u8* g_aiData_165E4B850;

static FORCEINLINE u32 AIType(u8* entity)
{
    s64 index = *reinterpret_cast<int*>(entity + 0x5b40);
    return *reinterpret_cast<u32*>(g_aiData_165E4B850 + 0x1e10 * index + 0x10dc);
}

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
using namespace ScriptEntityTests;

// @decomp va=0x140c82380 symbol=SQ_CheckAIType_140C82380 status=cleaned name=SQ_CheckAIType subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CheckAIType_140C82380(VM* vm)
{
    Value arg = vm->args[1];
    u8* entity = static_cast<u8*>(CastType(vm, &arg, &g_entityClass_1423A29D0));
    using IsAI = bool (*)(u8*);
    bool matches = entity && (*reinterpret_cast<IsAI**>(entity))[0x230 / 8](entity) &&
        (AIType(entity) - 9 <= 1);
    SQ_PushBool_141061CD0(vm, matches);
    return Finish(vm, 1);
}

// @decomp va=0x140d12670 symbol=SQ_QueryByName_140D12670 status=cleaned name=SQ_QueryByName subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryByName_140D12670(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[6];
    void* entity6 = CastType(vm, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    const char* name5 = args[5].stringObject + 0x40;
    float value4 = FloatArg(args[4]);
    float value3 = FloatArg(args[3]);
    float value2 = FloatArg(args[2]);
    arg = args[1];
    void* entity1 = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.tag = 0x05000002;
    arg.integer = QueryByName_140D0B8B0(entity1, value2, value3, value4, name5, entity6);
    return Push(vm, arg);
}

// @decomp va=0x140d14680 symbol=SQ_NotifyAtPoints_140D14680 status=cleaned name=SQ_NotifyAtPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_NotifyAtPoints_140D14680(VM* vm)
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
    Notify_140E87FD0(receiver, IntArg(vm->args[1]), first, second, payload,
        VectorArg(args[5]), VectorArg(args[6]), VectorArg(args[7]));
    return Finish(vm, 0);
}
