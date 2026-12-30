// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

using ScriptNumeric::VM;
extern "C" bool CheckTwoStrings_140C7D0A0(const char* first, const char* second);
extern "C" void SqPushBool_141061CD0(VM* vm, u32 value);

// @decomp va=0x140c836e0 symbol=SQ_CheckTwoStrings_140C836E0 status=cleaned name=SQ_CheckTwoStrings subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CheckTwoStrings_140C836E0(VM* vm)
{
    auto* args = vm->args + 1;
    SqPushBool_141061CD0(vm, CheckTwoStrings_140C7D0A0(args[0].stringObject + 0x40, args[1].stringObject + 0x40));
    if (!vm->shared->hasError)
        return 1;
    ScriptNumeric::SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
