// Server script test point, script test segment, script stop status effects, and related helpers.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void StopAll_140C34360(void*);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool TestPoint_140C5D880(void*, const float*);
extern "C" bool TestSegment_140C4CBF0(void*, const float*, const float*);
extern "C" void ApplyEntity_140C242F0(void*, void*, float);
extern "C" void ApplyPoint_140C1F7F0(void*, const float*, void*);

static FORCEINLINE const float* VectorData(const Value& value)
{
    return reinterpret_cast<const float*>(&value) + 1;
}

// @decomp va=0x140c84150 symbol=ScriptTestPoint_140C84150 status=cleaned name=ScriptTestPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTestPoint_140C84150(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushBool_141061CD0(vm, TestPoint_140C5D880(entity, VectorData(args[2])));
    return Finish(vm, 1);
}

// @decomp va=0x140c86790 symbol=ScriptTestSegment_140C86790 status=cleaned name=ScriptTestSegment subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTestSegment_140C86790(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushBool_141061CD0(vm, TestSegment_140C4CBF0(entity, VectorData(args[2]), VectorData(args[3])));
    return Finish(vm, 1);
}

// @decomp va=0x140c874b0 symbol=ScriptStopStatusEffects_140C874B0 status=cleaned name=ScriptStopStatusEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptStopStatusEffects_140C874B0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("%s passed null ent", "StatusEffect_StopAll");
    else
        StopAll_140C34360(entity);
    return Finish(vm, 0);
}

// @decomp va=0x140c88920 symbol=ScriptApplyEntity_140C88920 status=cleaned name=ScriptApplyEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140C88920(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyEntity_140C242F0(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x140c89ae0 symbol=ScriptApplyPoint_140C89AE0 status=cleaned name=ScriptApplyPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptApplyPoint_140C89AE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    ApplyPoint_140C1F7F0(receiver, VectorData(vm->args[1]), entity);
    return Finish(vm, 0);
}
