// Server script DoEntFire and DoEntFireNow dispatch helpers.
#include "vscript/script_instance.h"

namespace ScriptEntityFire
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void Fire_140C46310(const char*, const char*, const char*, float, void*, void*, bool);
}
using namespace ScriptEntityFire;

// @decomp va=0x140c854e0 symbol=SQ_DoEntFireNow_140C854E0 status=cleaned name=SQ_DoEntFireNow subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DoEntFireNow_140C854E0(VM* vm)
{
    Value arg = vm->args[5];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[4];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Value* args = vm->args;
    const char* action = args[2].stringObject + 0x40;
    if (action && *action)
        Fire_140C46310(args[1].stringObject + 0x40, action, args[3].stringObject + 0x40, 0.0f, activator, caller, true);
    else
        ReportError_1408DDB70("DoEntFireNow was sent a null or empty action!");
    return Finish(vm, 0);
}

// @decomp va=0x140c855a0 symbol=SQ_DoEntFire_140C855A0 status=cleaned name=SQ_DoEntFire subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DoEntFire_140C855A0(VM* vm)
{
    Value arg = vm->args[6];
    void* caller = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[5];
    void* activator = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Value* args = vm->args;
    float delay = args[4].type == 0x05000004 ? args[4].number : float(args[4].integer);
    const char* action = args[2].stringObject + 0x40;
    if (action && *action)
        Fire_140C46310(args[1].stringObject + 0x40, action, args[3].stringObject + 0x40, delay, activator, caller, false);
    else
        ReportError_1408DDB70("DoEntFire was sent a null or empty action!");
    return Finish(vm, 0);
}
