// @decomp-flags /fp:precise
// Server-side Squirrel boolean query, non-negative float setter, and float query bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const char g_ErrNegFloat224[];
extern "C" u32 g_SubStateOffset;
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" f32 Entity_QueryFloatA(void* ent, s32 a, s32 b, f32 c, f32 d);
extern "C" f32 Entity_QueryFloatB(void* ent, s32 a, s32 b, f32 c, f32 d);

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushFloat(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

// Returns bool at +0x6544 if flag +0x6588 is set, or if sub-object (+0x5F08) state is 1 or 3.
// @decomp va=0x140e7a5d0 symbol=SQ_Server_GetCondFlag6544 status=cleaned name=SQ_Server_GetCondFlag6544 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetCondFlag6544(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    bool res;
    if (ent[0x6588])
    {
        res = *reinterpret_cast<const bool*>(ent + 0x6544);
    }
    else
    {
        u8* sub = *reinterpret_cast<u8**>(ent + 0x5f08);
        s32 st = *reinterpret_cast<s32*>(sub + g_SubStateOffset);
        res = (st == 1 || st == 3) ? *reinterpret_cast<const bool*>(ent + 0x6544) : false;
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}

// Validates val >= 0.0f and writes it to float field at entity+0x224.
// @decomp va=0x140d15390 symbol=SQ_Server_SetNonNegFloat224 status=cleaned name=SQ_Server_SetNonNegFloat224 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNonNegFloat224(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 v = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    if (v < 0.0f)
        ScriptLogWarning(g_ErrNegFloat224);
    else
        *reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x224) = v;
    return FinishVoid(vm);
}

// Forwards (int, int, float, float) arguments to Entity_QueryFloatA and pushes the float result.
// @decomp va=0x140e66da0 symbol=SQ_Server_QueryFloatA status=cleaned name=SQ_Server_QueryFloatA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_QueryFloatA(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value* args = vm->args;
    f32 a4 = (args[4].type == 0x05000004) ? args[4].number : static_cast<f32>(args[4].integer);
    f32 a3 = (args[3].type == 0x05000004) ? args[3].number : static_cast<f32>(args[3].integer);
    s32 a2 = (args[2].type == 0x05000002) ? args[2].integer : static_cast<s32>(args[2].number);
    s32 a1 = (args[1].type == 0x05000002) ? args[1].integer : static_cast<s32>(args[1].number);
    return PushFloat(vm, Entity_QueryFloatA(raw, a1, a2, a3, a4));
}

// Forwards (int, int, float, float) arguments to Entity_QueryFloatB and pushes the float result.
// @decomp va=0x140e66eb0 symbol=SQ_Server_QueryFloatB status=cleaned name=SQ_Server_QueryFloatB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_QueryFloatB(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value* args = vm->args;
    f32 a4 = (args[4].type == 0x05000004) ? args[4].number : static_cast<f32>(args[4].integer);
    f32 a3 = (args[3].type == 0x05000004) ? args[3].number : static_cast<f32>(args[3].integer);
    s32 a2 = (args[2].type == 0x05000002) ? args[2].integer : static_cast<s32>(args[2].number);
    s32 a1 = (args[1].type == 0x05000002) ? args[1].integer : static_cast<s32>(args[1].number);
    return PushFloat(vm, Entity_QueryFloatB(raw, a1, a2, a3, a4));
}
