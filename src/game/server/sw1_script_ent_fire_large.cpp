// Server script ent fire now and script ent fire.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void FireInput_140C46660(void*, const char*, const char*, float, void*, void*, bool);
extern "C" void DoEntFireByInstanceHandle_140C46BB0(void*, const char*, const char*, float, void*, void*);

// @decomp va=0x140c852f0 symbol=ScriptEntFireNow_140C852F0 status=cleaned name=ScriptEntFireNow subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntFireNow_140C852F0(VM* vm)
{
    Value arg = vm->args[5];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[4];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const char* parameter = vm->args[3].stringObject + 0x40;
    const char* action = vm->args[2].stringObject + 0x40;
    arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!action || !*action)
        Error_1408DDB70("DoEntFireByInstanceHandleNow was sent a null or empty action!");
    else
        FireInput_140C46660(entity, action, parameter, 0, activator, caller, true);
    return Finish(vm, 0);
}

// @decomp va=0x140c853f0 symbol=ScriptEntFire_140C853F0 status=cleaned name=ScriptEntFire subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntFire_140C853F0(VM* vm)
{
    Value arg = vm->args[6];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[5];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& time = vm->args[4];
    float delay = time.type == 0x05000004 ? time.number : float(time.integer);
    const char* parameter = vm->args[3].stringObject + 0x40;
    const char* action = vm->args[2].stringObject + 0x40;
    arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    DoEntFireByInstanceHandle_140C46BB0(entity, action, parameter, delay, activator, caller);
    return Finish(vm, 0);
}
