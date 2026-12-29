// Server script insert sound.
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" int InsertSound_140E06BD0(int, const float*, int, float, void*, int, void*);

static FORCEINLINE float FloatArgument(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

static FORCEINLINE int IntegerArgument(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

// @decomp va=0x140c84e50 symbol=ScriptInsertSound_140C84E50 status=cleaned name=ScriptInsertSound subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptInsertSound_140C84E50(VM* vm)
{
    const Value* args = vm->args;
    float duration = FloatArgument(args[7]);
    float volume = FloatArgument(args[6]);
    int context = IntegerArgument(args[4]);
    int type = IntegerArgument(args[3]);
    Value arg = args[2];
    void* target = CastType(vm, &arg, &g_entityClass_1423A29D0);
    arg = vm->args[1];
    void* owner = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    InsertSound_140E06BD0(type | context, reinterpret_cast<const float*>(&args[5]) + 1, int(volume), duration, owner, 0, target);
    return Finish(vm, 0);
}
