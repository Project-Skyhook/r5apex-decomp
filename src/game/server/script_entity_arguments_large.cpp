// Server script bindings forwarding entity and sound target arguments.
#include "vscript/script_instance.h"

namespace ScriptEntityArgs
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" bool Query_140BFF360(void*, float, float, float);
extern "C" void Apply_140C24060(void*, void*, float, float);
extern "C" void ApplyNamed_140B518F0(void*, void*, float, float, const char*);
extern "C" void InsertSound_140E06BD0(int, const void*, int, float, void*, int, void*);
extern "C" void ApplyFlags_140CB8D50(int, void*, int, bool, bool);
extern "C" void ApplyAt_140D4A2F0(int, const void*, void*, void*, float);
extern "C" void ApplyBetween_140D49DB0(int, const void*, void*, void*, const void*);
extern "C" void ApplyPair_140E334E0(void*, void*, void*, const void*, float);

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
using namespace ScriptEntityArgs;

// @decomp va=0x140c84f70 symbol=SQ_InsertSoundTarget_140C84F70 status=cleaned name=SQ_InsertSoundTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_InsertSoundTarget_140C84F70(VM* vm)
{
    Value* args = vm->args;
    float duration = FloatArg(args[6]);
    float volume = FloatArg(args[5]);
    int context = IntArg(args[3]);
    int type = IntArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    InsertSound_140E06BD0(type | context, VectorArg(args[4]), int(volume), duration, nullptr, 0, entity);
    return Finish(vm, 0);
}

// @decomp va=0x140c85060 symbol=SQ_InsertSoundOwner_140C85060 status=cleaned name=SQ_InsertSoundOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_InsertSoundOwner_140C85060(VM* vm)
{
    Value* args = vm->args;
    float duration = FloatArg(args[6]);
    float volume = FloatArg(args[5]);
    int context = IntArg(args[3]);
    int type = IntArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    InsertSound_140E06BD0(type | context, VectorArg(args[4]), int(volume), duration, entity, 0, nullptr);
    return Finish(vm, 0);
}

// @decomp va=0x140c88b40 symbol=SQ_Apply_140C88B40 status=cleaned name=SQ_Apply subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_Apply_140C88B40(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140C24060(receiver, entity, first, second);
    return Finish(vm, 0);
}

// @decomp va=0x140c8cfb0 symbol=SQ_QueryEntityFloats_140C8CFB0 status=cleaned name=SQ_QueryEntityFloats subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_QueryEntityFloats_140C8CFB0(VM* vm)
{
    Value* args = vm->args;
    float third = FloatArg(args[4]);
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    SQ_PushBool_141061CD0(vm, Query_140BFF360(entity, first, second, third));
    return Finish(vm, 1);
}

// @decomp va=0x140d21540 symbol=SQ_ApplyNamed_140D21540 status=cleaned name=SQ_ApplyNamed subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyNamed_140D21540(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    const char* name = args[4].stringObject + 0x40;
    float second = FloatArg(args[3]);
    float first = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyNamed_140B518F0(receiver, entity, first, second, name);
    return Finish(vm, 0);
}

// @decomp va=0x140d24d60 symbol=SQ_ApplyFlags_140D24D60 status=cleaned name=SQ_ApplyFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyFlags_140D24D60(VM* vm)
{
    Value* args = vm->args;
    int last = args[5].integer;
    int first = args[4].integer;
    int index = IntArg(args[3]);
    Value arg = args[2];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    int type = IntArg(vm->args[1]);
    ApplyFlags_140CB8D50(type, entity, index, first != 0, last != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e621b0 symbol=SQ_ApplyAt_140E621B0 status=cleaned name=SQ_ApplyAt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyAt_140E621B0(VM* vm)
{
    Value* args = vm->args;
    float scale = FloatArg(args[5]);
    Value arg = args[4];
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[3];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    int type = IntArg(vm->args[1]);
    ApplyAt_140D4A2F0(type, VectorArg(vm->args[2]), first, second, scale);
    return Finish(vm, 0);
}

// @decomp va=0x140e62580 symbol=SQ_ApplyBetween_140E62580 status=cleaned name=SQ_ApplyBetween subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyBetween_140E62580(VM* vm)
{
    Value* args = vm->args;
    Value arg = args[4];
    void* second = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[3];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    int type = IntArg(vm->args[1]);
    ApplyBetween_140D49DB0(type, VectorArg(vm->args[2]), first, second, VectorArg(args[5]));
    return Finish(vm, 0);
}

// @decomp va=0x140e660b0 symbol=SQ_ApplyPair_140E660B0 status=cleaned name=SQ_ApplyPair subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ApplyPair_140E660B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    float value = FloatArg(args[4]);
    Value arg = args[2];
    void* second = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyPair_140E334E0(receiver, first, second, VectorArg(args[3]), value);
    return Finish(vm, 0);
}
