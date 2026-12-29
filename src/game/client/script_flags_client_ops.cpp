#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script helpers: applies client script flag masks.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

struct ClientService { const void* const* methods; };
using SetFlag = void (*)(ClientService*, bool);

static FORCEINLINE int CheckError(VM* vm, SharedState* state)
{
    if (!state->hasError)
        return 0;
    SQ_HandleError_141055B50(state->errorHandler, vm);
    return -1;
}

extern "C" ClientService* g_ClientService_14D40B380;

// @decomp va=0x1407ad820 symbol=Client_ApplyScriptFlag_7AD820 status=cleaned name=Client_ApplyScriptFlag_7AD820 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_ApplyScriptFlag_7AD820(VM* vm)
{
    ClientService* service = g_ClientService_14D40B380;
    reinterpret_cast<SetFlag>(service->methods[39])(service, vm->args[1].integer != 0);
    return CheckError(vm, vm->shared);
}

extern "C" ClientService* g_ClientService_14D415040;

// @decomp va=0x1407afb60 symbol=Client_ApplyScriptFlag_7AFB60 status=cleaned name=Client_ApplyScriptFlag_7AFB60 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_ApplyScriptFlag_7AFB60(VM* vm)
{
    ClientService* service = g_ClientService_14D415040;
    reinterpret_cast<SetFlag>(service->methods[213])(service, vm->args[1].integer != 0);
    return CheckError(vm, vm->shared);
}

// @decomp va=0x1407afbc0 symbol=Client_ApplyScriptFlag_7AFBC0 status=cleaned name=Client_ApplyScriptFlag_7AFBC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_ApplyScriptFlag_7AFBC0(VM* vm)
{
    ClientService* service = g_ClientService_14D415040;
    reinterpret_cast<SetFlag>(service->methods[215])(service, vm->args[1].integer != 0);
    return CheckError(vm, vm->shared);
}
