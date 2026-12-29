// Shared weapons: SmartAmmo script bindings for setting and tracking targets.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ApplyEntity_140FB9370(void*, void*, float);
extern "C" void ApplyEntity_140FBB260(void*, void*, float);

extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x141025be0 symbol=ScriptSetTarget_141025BE0 status=cleaned name=ScriptSetTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptSetTarget_141025BE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("SmartAmmo_Script_SetTarget: invalid target");
    else
        ApplyEntity_140FB9370(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x141025890 symbol=ScriptTrackEntity_141025890 status=cleaned name=ScriptTrackEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTrackEntity_141025890(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("SmartAmmo_TrackEntity(): no entity given.\n");
    else
        ApplyEntity_140FBB260(receiver, entity, value);
    return Finish(vm, 0);
}
