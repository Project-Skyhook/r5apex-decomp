// Server script trace entity and script query entity.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern "C" void* Query_140C46C90(const char*, const float*, const char*, int);
extern "C" void* Trace_140F95DE0(const float*, float, float, const float*, float, float, float, void*);

static FORCEINLINE float Float(const Value& arg)
{
    return arg.type == 0x05000004 ? arg.number : float(arg.integer);
}

static FORCEINLINE const float* VectorData(const Value& arg)
{
    return reinterpret_cast<const float*>(&arg) + 1;
}
}

// @decomp va=0x140c84040 symbol=ScriptTraceEntity_140C84040 status=cleaned name=ScriptTraceEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTraceEntity_140C84040(VM* vm)
{
    Value arg = vm->args[8];
    void* ignored = CastType(vm, &arg, &g_entityClass_1423A29D0);
    const Value* args = vm->args;
    void* entity = Trace_140F95DE0(VectorData(args[1]), Float(args[2]), Float(args[3]),
        VectorData(args[4]), Float(args[5]), Float(args[6]), Float(args[7]), ignored);
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}

// @decomp va=0x140c85270 symbol=ScriptQueryEntity_140C85270 status=cleaned name=ScriptQueryEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptQueryEntity_140C85270(VM* vm)
{
    const Value* args = vm->args;
    int index = args[4].type == 0x05000002 ? args[4].integer : int(args[4].number);
    const char* parameter = args[3].stringObject + 0x40;
    const char* name = args[1].stringObject + 0x40;
    void* entity = Query_140C46C90(name, VectorData(args[2]), parameter, index);
    PushEntity_140B38440(vm, entity);
    return Finish(vm, 1);
}
