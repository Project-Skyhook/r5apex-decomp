// Shared weapons: script bindings applying a float parameter to an entity.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyEntity_140A54FA0(void*, void*, float);
extern "C" void ApplyEntity_140A55800(void*, void*, float);

// @decomp va=0x140a65ab0 symbol=ScriptApplyEntity_140A65AB0 status=cleaned name=ScriptApplyEntity_A65AB0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140A65AB0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    ApplyEntity_140A54FA0(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x140a65780 symbol=ScriptApplyEntity_140A65780 status=cleaned name=ScriptApplyEntity_A65780 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140A65780(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    ApplyEntity_140A55800(receiver, entity, value);
    return Finish(vm, 0);
}
