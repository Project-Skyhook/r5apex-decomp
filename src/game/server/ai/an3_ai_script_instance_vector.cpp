// Server AI apply script AI instance vector.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_1423A29D0;
extern "C" void ApplyAIInstanceVector_140EC0E50(void*, void*, const void*);
}

// @decomp va=0x140f3adf0 symbol=ApplyScriptAIInstanceVector_140F3ADF0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int ApplyScriptAIInstanceVector_140F3ADF0(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    ApplyAIInstanceVector_140EC0E50(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4);
    return Finish(vm, 0);
}
