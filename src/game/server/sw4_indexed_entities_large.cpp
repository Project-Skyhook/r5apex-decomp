// Server apply indexed entity.
#include "vscript/script_instance.h"
using namespace ScriptBinding;

extern SQTypeTag g_entityClass_1423A29D0;
extern void Apply_140E476F0(int, void*);
extern void Apply_140E47630(int, void*);

// @decomp va=0x140e640e0 symbol=ApplyIndexedEntity_140E640E0 status=cleaned name=ApplyIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ApplyIndexedEntity_140E640E0(VM* vm)
{
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& index = vm->args[1];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Apply_140E476F0(value, entity);
    return Finish(vm, 0);
}

// @decomp va=0x140e64160 symbol=ApplyIndexedEntity_140E64160 status=cleaned name=ApplyIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ApplyIndexedEntity_140E64160(VM* vm)
{
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& index = vm->args[1];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Apply_140E47630(value, entity);
    return Finish(vm, 0);
}
