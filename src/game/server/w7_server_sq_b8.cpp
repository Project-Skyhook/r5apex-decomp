// @decomp-flags /fp:precise
// Server-side Squirrel slot queries, packed bitfields, and global setters.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct HashEntry_SB8
{
    u64 m_Key;   // +0x00
    u64 pad08;
    u8* m_pVal;  // +0x10
    u64 pad18;
}; // 0x20

extern "C" HashEntry_SB8 g_Hash_e757f0[0x40000];
extern "C" const char* g_NameTbl_e757f0[];
extern "C" s32 g_Off_e757f0;
extern "C" const char g_Empty_e757f0[];

extern "C" HashEntry_SB8 g_Hash_e75670[0x40000];
extern "C" const char g_Empty_e75670[];

extern "C" const char g_Err_c8a8c0[];
extern "C" const char g_Empty_c8a8c0[];
extern "C" const char g_Err_c8a990[];
extern "C" const char g_Empty_c8a990[];
extern "C" const char g_Err_d1e150[];
extern "C" const char g_Err_d20400[];
extern "C" const char g_Err_d15e20[];
extern "C" const char g_Err_d15d80[];
extern "C" const char g_Err_e79ac0[];

extern "C" const char g_ErrA_d25e60[];
extern "C" const char g_ErrB_d25e60[];
extern "C" const f32 g_MinB_d25e60;
extern "C" f32 g_ValA_d25e60;
extern "C" f32 g_ValB_d25e60;

extern "C" u8* g_pActive_d25550;
extern "C" u8* g_pRef_d25550;
extern "C" const char g_ErrNull_d25550[];
extern "C" const char g_ErrMatch_d25550[];
extern "C" const char g_ErrMatchArg_d25550[];
extern "C" const char g_ErrRange_d25550[];

extern "C" s32 g_State_e61ef0;
extern "C" u64 g_Ptr_e61ef0;
extern "C" const char g_ErrLow_e61ef0[];
extern "C" const char g_ErrHigh_e61ef0[];

extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);
extern "C" void SQ_PushString_141061B50(VM* vm, const char* s, s32 len);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);

static FORCEINLINE s32 FinishVoid_SB8(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne_SB8(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_SB8(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

// @decomp va=0x140d25e60 symbol=SQ_SetGlobalFloatPair_d25e60 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetGlobalFloatPair_d25e60(VM* vm)
{
    const Value* args = vm->args;
    f32 b = (args[2].type == 0x05000004) ? args[2].number : static_cast<f32>(args[2].integer);
    f32 a = (args[1].type == 0x05000004) ? args[1].number : static_cast<f32>(args[1].integer);
    if (a < 0.0f)
    {
        LogWarning_1408ddb70(g_ErrA_d25e60, static_cast<double>(a));
    }
    else if (b < g_MinB_d25e60)
    {
        LogWarning_1408ddb70(g_ErrB_d25e60, static_cast<double>(b));
    }
    else
    {
        g_ValA_d25e60 = a;
        g_ValB_d25e60 = b;
    }
    return FinishVoid_SB8(vm);
}

// @decomp va=0x140d25550 symbol=SQ_SetGlobalActiveInt_d25550 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetGlobalActiveInt_d25550(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* cur = g_pActive_d25550;
    if (!cur)
        LogWarning_1408ddb70(g_ErrNull_d25550);
    else if (cur != g_pRef_d25550)
        LogWarning_1408ddb70(g_ErrMatch_d25550, g_ErrMatchArg_d25550);
    else if (val <= -1)
        LogWarning_1408ddb70(g_ErrRange_d25550, -1);
    else
        *reinterpret_cast<s32*>(cur + 0x9c) = val;
    return FinishVoid_SB8(vm);
}

// @decomp va=0x140e61ef0 symbol=SQ_ResetGlobalState_e61ef0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ResetGlobalState_e61ef0(VM* vm)
{
    if (g_State_e61ef0 < 2)
    {
        LogWarning_1408ddb70(g_ErrLow_e61ef0);
    }
    else if (g_State_e61ef0 > 2)
    {
        LogWarning_1408ddb70(g_ErrHigh_e61ef0);
    }
    else
    {
        g_Ptr_e61ef0 = 0;
        g_State_e61ef0 = 3;
    }
    return FinishVoid_SB8(vm);
}
