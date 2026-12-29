// @decomp-flags /fp:precise
// Server-side Squirrel global state and parameter setter bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const char g_ErrPairA[];
extern "C" const char g_ErrPairB[];
extern "C" const f32 g_MinPairB;
extern "C" f32 g_GlobalFloatA;
extern "C" f32 g_GlobalFloatB;

extern "C" u8* g_pActiveContext;
extern "C" u8* g_pExpectedContext;
extern "C" const char g_ErrCtxNull[];
extern "C" const char g_ErrCtxMismatch[];
extern "C" const char g_ErrCtxMismatchArg[];
extern "C" const char g_ErrCtxRange[];

extern "C" s32 g_GlobalPhaseState;
extern "C" u64 g_GlobalPhasePtr;
extern "C" const char g_ErrPhaseTooLow[];
extern "C" const char g_ErrPhaseTooHigh[];

extern "C" void ScriptLogWarning(const char* fmt, ...);

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Validates a >= 0.0f and b >= g_MinPairB, then stores both into global state.
// @decomp va=0x140d25e60 symbol=SQ_Server_SetGlobalFloatPair status=cleaned name=SQ_Server_SetGlobalFloatPair subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetGlobalFloatPair(VM* vm)
{
    const Value* args = vm->args;
    f32 b = (args[2].type == 0x05000004) ? args[2].number : static_cast<f32>(args[2].integer);
    f32 a = (args[1].type == 0x05000004) ? args[1].number : static_cast<f32>(args[1].integer);
    if (a < 0.0f)
    {
        ScriptLogWarning(g_ErrPairA, static_cast<double>(a));
    }
    else if (b < g_MinPairB)
    {
        ScriptLogWarning(g_ErrPairB, static_cast<double>(b));
    }
    else
    {
        g_GlobalFloatA = a;
        g_GlobalFloatB = b;
    }
    return FinishVoid(vm);
}

// Validates that the active context matches g_pExpectedContext and val > -1, then sets +0x9C.
// @decomp va=0x140d25550 symbol=SQ_Server_SetActiveContextInt status=cleaned name=SQ_Server_SetActiveContextInt subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetActiveContextInt(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* cur = g_pActiveContext;
    if (!cur)
        ScriptLogWarning(g_ErrCtxNull);
    else if (cur != g_pExpectedContext)
        ScriptLogWarning(g_ErrCtxMismatch, g_ErrCtxMismatchArg);
    else if (val <= -1)
        ScriptLogWarning(g_ErrCtxRange, -1);
    else
        *reinterpret_cast<s32*>(cur + 0x9c) = val;
    return FinishVoid(vm);
}

// Requires g_GlobalPhaseState == 2, then clears g_GlobalPhasePtr and advances state to 3.
// @decomp va=0x140e61ef0 symbol=SQ_Server_ResetGlobalPhaseState status=cleaned name=SQ_Server_ResetGlobalPhaseState subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_ResetGlobalPhaseState(VM* vm)
{
    if (g_GlobalPhaseState < 2)
    {
        ScriptLogWarning(g_ErrPhaseTooLow);
    }
    else if (g_GlobalPhaseState > 2)
    {
        ScriptLogWarning(g_ErrPhaseTooHigh);
    }
    else
    {
        g_GlobalPhasePtr = 0;
        g_GlobalPhaseState = 3;
    }
    return FinishVoid(vm);
}
