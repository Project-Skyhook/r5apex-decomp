// Server entities find by classname within.
#include "vscript/script_instance.h"

namespace EntitySearch
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void* FindClass_140D377E0(float, void*, const char*, const void*, float);
extern void* FindName_140D375E0(float, void*, const char*, const void*, float);
}
using namespace EntitySearch;

// @decomp va=0x140e646a0 symbol=Entities_FindByClassnameWithin_140E646A0 status=cleaned name=Entities_FindByClassnameWithin subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindByClassnameWithin_140E646A0(VM* vm)
{
    Value* args = vm->args;
    float radius = args[4].type == 0x5000004 ? args[4].number : float(args[4].integer);
    const void* center = reinterpret_cast<const u8*>(&args[3]) + 4;
    const char* label = args[2].stringObject;
    Value arg = args[1];
    void* start = CastType(vm, &arg, &g_entityClass_1423A29D0);
    void* found = FindClass_140D377E0(arg.tagLane, start, label + 0x40, center, radius);
    PushEntity_140B38440(vm, found);
    return Finish(vm, 1);
}
