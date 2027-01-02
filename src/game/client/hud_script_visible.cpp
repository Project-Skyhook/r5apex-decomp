#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" void HudElement_SetScriptVisible(const Value*, bool);

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x1409be2c0 symbol=Adapter_SetScriptVisible_1409BE2C0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Adapter_SetScriptVisible_1409BE2C0(VM* vm)
{
    Value* args = vm->args;
    const Value* last = PointerOps::ThroughCarry(args);
    Value arg = args[1];
    Value* receiver = arg.type == 0x1000001 ? nullptr : &arg;
    _ReadBarrier();
    HudElement_SetScriptVisible(receiver, last[2].integer != 0);
    return Finish(vm);
}
