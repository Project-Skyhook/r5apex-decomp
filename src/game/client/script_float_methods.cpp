#include "tier0/platform.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" const SQTypeTag g_entityTag_141F30CF0;
extern "C" const SQTypeTag g_entityTag_1423A29D0;
extern "C" void EntityMethod_140874570(void* entity, float value);
extern "C" void EntityMethod_140C01AD0(void* entity, float value);
extern "C" void EntityMethod_140CB5BE0(void* entity, float value);
extern "C" bool StatusEffect_SetNewDuration_14089D020(void* entity, int index, float value);
extern "C" int StatusEffect_AddEndless_14089CE50(void* entity, int index, float value);
// This binding's three-argument predicate resolves to the shared false stub.
extern "C" bool EntityPredicate_1401F9930(void* receiver, void* entity, float value);

static FORCEINLINE float FloatArgument(const Value& value)
{
    return value.type == 0x05000004 ? value.number : static_cast<float>(value.integer);
}

template<class Method>
static FORCEINLINE int ApplyFloat(VM* vm, const SQTypeTag* tag, Method method)
{
    const float value = FloatArgument(vm->args[2]);
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, tag);
    method(entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x1406a5aa0 symbol=SQEntity_TestFloat_1406A5AA0 status=cleaned name=sub_1406a5aa0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQEntity_TestFloat_1406A5AA0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const float value = FloatArgument(vm->args[2]);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityTag_141F30CF0);
    SQ_PushBool_141061CD0(vm, EntityPredicate_1401F9930(receiver, entity, value));
    return Finish(vm, 1);
}

// @decomp va=0x1408fad80 symbol=SQStatusEffect_SetNewDuration_1408FAD80 status=cleaned name=sub_1408fad80 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQStatusEffect_SetNewDuration_1408FAD80(VM* vm)
{
    const float value = FloatArgument(vm->args[3]);
    const Value& key = vm->args[2];
    const int index = key.type == 0x05000002 ? key.integer : static_cast<int>(key.number);
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityTag_141F30CF0);
    SQ_PushBool_141061CD0(vm, StatusEffect_SetNewDuration_14089D020(entity, index, value));
    return Finish(vm, 1);
}

// @decomp va=0x1408fb540 symbol=SQStatusEffect_AddEndless_1408FB540 status=cleaned name=sub_1408fb540 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQStatusEffect_AddEndless_1408FB540(VM* vm)
{
    const float value = FloatArgument(vm->args[3]);
    const Value& key = vm->args[2];
    const int index = key.type == 0x05000002 ? key.integer : static_cast<int>(key.number);
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityTag_141F30CF0);
    arg.tag = 0x05000002;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.integer = StatusEffect_AddEndless_14089CE50(entity, index, value);
    return Push(vm, arg);
}

// @decomp va=0x1408fe0f0 symbol=SQEntity_ApplyFloat_1408FE0F0 status=cleaned name=sub_1408fe0f0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQEntity_ApplyFloat_1408FE0F0(VM* vm)
{
    return ApplyFloat(vm, &g_entityTag_141F30CF0, EntityMethod_140874570);
}

// @decomp va=0x140c8ca30 symbol=SQEntity_ApplyFloat_140C8CA30 status=cleaned name=sub_140c8ca30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQEntity_ApplyFloat_140C8CA30(VM* vm)
{
    return ApplyFloat(vm, &g_entityTag_1423A29D0, EntityMethod_140C01AD0);
}

// @decomp va=0x140d24fc0 symbol=SQEntity_ApplyFloat_140D24FC0 status=cleaned name=sub_140d24fc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQEntity_ApplyFloat_140D24FC0(VM* vm)
{
    return ApplyFloat(vm, &g_entityTag_1423A29D0, EntityMethod_140CB5BE0);
}
