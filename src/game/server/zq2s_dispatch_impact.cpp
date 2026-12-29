// @decomp-ltcg
#include "vscript/script_instance.h"

namespace ScriptEntityActions
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ScriptError_1408DDB70(const char*, ...);
struct Methods
{
    void* reserved[91];
    void (*dispatch)(void*, void*, const void*, const void*, const void*, short, int, int, int, void*, s64);
};

static FORCEINLINE int IntArg(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}

static FORCEINLINE const void* VectorArg(const Value& value)
{
    return reinterpret_cast<const u8*>(&value) + 4;
}
}
using namespace ScriptEntityActions;

extern "C" __declspec(dllexport) void* KeepImpactCast(VM*, const Value* value, const SQTypeTag* tag)
{
    return CastType(value->tagLane, value, tag);
}

// @decomp va=0x140d14e80 symbol=SQ_DispatchImpactEffects_140D14E80 status=cleaned name=DispatchImpactEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_DispatchImpactEffects_140D14E80(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int flags = IntArg(args[10]);
    Value arg = args[9];
    void* source = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    args = vm->args;
    int index8 = IntArg(args[8]);
    int index7 = IntArg(args[7]);
    int index6 = IntArg(args[6]);
    int index5 = IntArg(args[5]);
    arg = args[1];
    void* hit = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!hit)
        ScriptError_1408DDB70("DispatchImpactEffects: No hit entity given");
    else
        (*static_cast<Methods**>(receiver))->dispatch(receiver, hit, VectorArg(args[2]), VectorArg(args[3]),
            VectorArg(args[4]), short(index5), index6, index7, index8, source, flags);
    return Finish(vm, 0);
}
