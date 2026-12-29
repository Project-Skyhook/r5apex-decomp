#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveAxisCallback.
// ---------------------------------------------------------------------------

namespace ClientAxis
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

using namespace ScriptNumeric;

struct CallbackList
{
    byte data[0xc0];
};

struct InputState
{
    bool enabled;
    byte reserved[0x8b7];
    CallbackList axis[6];
};

extern "C" InputState* g_InputState_14D4152A0[];
extern "C" int RemoveCallback_1407842F0(VM*, CallbackList*, Value*);

static FORCEINLINE InputState* GetInputState()
{
    unsigned index = *reinterpret_cast<unsigned*>(static_cast<byte*>(GetVM()) + 0x38);
    return g_InputState_14D4152A0[index];
}

static FORCEINLINE int Finish(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1407a65d0 symbol=RemoveAxisCallback_1407A65D0 status=cleaned name=RemoveAxisCallback subsys=client_entities
extern "C" DECOMP_NOINLINE int RemoveAxisCallback_1407A65D0(VM* vm)
{
    InputState* input = GetInputState();
    const Value& arg = vm->args[1];
    // The binding requires a numeric axis ID.
    int axis;
    if (arg.type & 0x4000000)
        axis = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    int result = 0;
    if (unsigned(axis) <= 5)
    {
        Value callback = vm->args[2];
        if (callback.type != 0x8000100)
        {
            ScriptError_1408DDB70("Second argument should be a function");
            result = -1;
        }
        else if (RemoveCallback_1407842F0(vm, &input->axis[axis], &callback) < 0)
        {
            ScriptError_1408DDB70("Specified callback was not registered for axis ID %d", axis);
            result = -1;
        }
    }
    else
    {
        ScriptError_1408DDB70("Invalid axis ID %d", axis);
        result = -1;
    }
    return Finish(vm, result);
}
}
