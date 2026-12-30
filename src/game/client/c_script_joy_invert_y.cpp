#include "tier1/convar_ref.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
using ConsoleVariable::ConVarRef;

static FORCEINLINE int Finish(VM* vm, int result)
{
    if (!vm->shared->hasError)
        return result;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x1407b0f00 symbol=SetJoyInvertY_1407B0F00 status=cleaned name=SetJoyInvertY subsys=client_entities
extern "C" DECOMP_NOINLINE int SetJoyInvertY_1407B0F00(VM* vm)
{
    int enabled = vm->args[1].integer;
    ConVarRef var("joy_inverty");
    var.object->methods->SetInt(var.object, enabled != 0);
    u64 vmValue;
    _addcarry_u64(0, reinterpret_cast<u64>(vm), 0, &vmValue);
    vm = reinterpret_cast<VM*>(vmValue);
    return Finish(vm, 0);
}
