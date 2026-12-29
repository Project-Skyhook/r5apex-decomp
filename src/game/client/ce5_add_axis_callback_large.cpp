#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: AddAxisCallback.
// ---------------------------------------------------------------------------

namespace ClientAxisCallback
{
using namespace ScriptBinding;
struct CallbackList { byte data[0xc0]; };
struct Input
{
    byte reserved[0x8b8];
    CallbackList axes[6];
};
struct Client { byte reserved[0x38]; u32 index; };
extern "C" Input* g_Inputs_14D4152A0[];
extern "C" Client* GetClient_140C44B60();
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" int AddCallback_1407840A0(VM*, CallbackList*, Value*, bool, bool, const char*, int);

// @decomp va=0x1407a6500 symbol=AddAxisCallback_1407A6500 status=cleaned name=AddAxisCallback subsys=client_entities
extern "C" DECOMP_NOINLINE int AddAxisCallback_1407A6500(VM* vm)
{
    Value* args = vm->args;
    // The binding requires a numeric axis ID.
    int axis;
    if (args[1].type & 0x04000000)
        axis = args[1].type == 0x05000004 ? int(args[1].number) : args[1].integer;
    int result;
    if (unsigned(axis) <= 5)
    {
        Value callback = args[2];
        Input* input = g_Inputs_14D4152A0[GetClient_140C44B60()->index];
        result = AddCallback_1407840A0(vm, &input->axes[axis], &callback, true, false,
                                      "Too many axis callbacks for axis ID %d", axis);
    }
    else
    {
        ReportError_1408DDB70("Invalid axis ID %d", axis);
        result = -1;
    }
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
