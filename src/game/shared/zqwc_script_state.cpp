// Shared weapons: script binding applying a typed pair value.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" SQTypeTag g_typeTag_1423A29D0;
extern "C" void ApplyPair_140FA4890(void*, void*);

// @decomp va=0x140fe3200 symbol=ScriptApplyPair_140FE3200 status=cleaned name=ScriptApplyPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyPair_140FE3200(VM* vm)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_typeTag_1423A29D0);
    arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, &g_typeTag_1423A29D0);
    ApplyPair_140FA4890(instance, other);
    return Finish(vm, 0);
}
