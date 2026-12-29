// Server script query.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void ReportError_1408DDB70(const char*, ...);
struct WeaponState { byte pad[0x16d8]; byte pending[2]; };

// @decomp va=0x140d20400 symbol=ScriptQuery_140D20400 status=cleaned name=ScriptQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptQuery_140D20400(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto& arg = vm->args[1];
    int slot = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int status = 1;
    int result;
    if (unsigned(slot) >= 3)
    {
        ReportError_1408DDB70("IsSwitching: Invalid weapon slot specified: %d", slot);
        result = 0;
    }
    else if (unsigned(slot) < 2 && static_cast<WeaponState*>(receiver)->pending[slot] != 0xff)
        result = status;
    else
        result = 0;
    PushBool_141061CD0(vm, result);
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
