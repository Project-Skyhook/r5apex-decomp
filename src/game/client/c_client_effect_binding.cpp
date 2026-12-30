#include "game/shared/script_vector_getters.h"
#include "vscript/script_instance.h"

using namespace ScriptVector;
extern "C" void* CreateClientEffect_1406E2880(const char*, int, Position, Position, float, float);
extern "C" void PushEntity_1405A90B0(VM*, void*);

// @decomp va=0x1407b2110 symbol=SQ_CreateClientEffect_1407B2110 status=cleaned name=SQ_CreateClientEffect subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CreateClientEffect_1407B2110(VM* vm)
{
    const Value* args = vm->args;
    const float last = FloatArg(args[6]);
    const float first = FloatArg(args[5]);
    const int index = IntegerArg(args[2]);
    const char* name = args[1].stringObject + 0x40;
    void* entity = CreateClientEffect_1406E2880(name, index,
        *VectorArg(args[3]), *VectorArg(args[4]), first, last);
    PushEntity_1405A90B0(vm, entity);
    return ScriptBinding::Finish(vm, 1);
}
