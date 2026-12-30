#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptWarn_1408DDB70(const char*, ...);
extern "C" void PushString_141061B50(VM*, const char*, int);

// @decomp va=0x1407a5e20 symbol=Sq_PushKeyString_1407A5E20 status=cleaned name=Sq_PushKeyString subsys=client_entities
extern "C" DECOMP_NOINLINE int Sq_PushKeyString_1407A5E20(VM* vm)
{
    const u32 index = vm->top - 1;
    auto* stack = vm->stack;
    int ret;
    if (stack[index].type != 0x8000010)
    {
        ScriptWarn_1408DDB70("Expected a string as value for key.");
        ret = 0;
    }
    else
    {
        PushString_141061B50(vm, vm->stack[index].stringObject + 0x40, -1);
        ret = 1;
    }
    auto* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        return -1;
    }
    return ret;
}
