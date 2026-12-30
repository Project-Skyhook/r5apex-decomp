// @decomp-flags /fp:precise

// Server-side Squirrel entity vector, edict, flag, float, and global state setter/query bindings.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Computes x^2 + y^2 from the float pair at entity offsets +0x6B74 / +0x6B78.
// @decomp va=0x140e76200 symbol=SQ_Server_GetXYDistSq6B74 status=cleaned name=SQ_Server_GetXYDistSq6B74 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetXYDistSq6B74(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    Value res = {};
    res.tag = 0x05000004;
    u8* ent = static_cast<u8*>(raw);
    f32 y = *reinterpret_cast<f32*>(ent + 0x6b78);
    f32 x = *reinterpret_cast<f32*>(ent + 0x6b74);
    res.number = x * x + y * y;
    return Push(vm, res);
}

// Updates Vector3 at entity+0x3CC and invokes NetworkStateChanged (vfunc +0x728) if modified.
// @decomp va=0x140d1bb90 symbol=SQ_Server_SetNetVec3_3CC status=cleaned name=SQ_Server_SetNetVec3_3CC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_3CC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const f32* src = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    f32* f = reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x3cc);
    if (src[0] != f[0] || src[1] != f[1] || src[2] != f[2])
    {
        u8* base = reinterpret_cast<u8*>(f) - 0x3cc;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x728 / 8])(base, f);
        f[0] = src[0];
        f[1] = src[1];
        f[2] = src[2];
    }
    return FinishVoid(vm);
}

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x78];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;
extern "C" void*** g_pEdictServiceA;
extern "C" void*** g_pEdictServiceB;
extern "C" const char g_ErrBoundedInt4[];
extern "C" void ScriptLogWarning(const char* fmt, ...);

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pServerGlobals_14D4EC368->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 PushInt(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

// Invokes g_pEdictServiceA vfunc +0x90 with the entity's edict index (or 0 if invalid).
// @decomp va=0x140e6e330 symbol=SQ_Server_CallEdictService90 status=cleaned name=SQ_Server_CallEdictService90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CallEdictService90(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(raw) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    reinterpret_cast<void(*)(void*, s32)>((*g_pEdictServiceA)[0x90 / 8])(g_pEdictServiceA, p);
    return FinishVoid(vm);
}

// Queries g_pEdictServiceB vfunc +0x118 with the entity's edict index and pushes the s16 result.
// @decomp va=0x140d18ce0 symbol=SQ_Server_GetEdictShort118 status=cleaned name=SQ_Server_GetEdictShort118 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictShort118(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u16 idx = *reinterpret_cast<u16*>(static_cast<u8*>(raw) + 0x58);
    s16 res = reinterpret_cast<s16(*)(void*, u32)>((*g_pEdictServiceB)[0x118 / 8])(g_pEdictServiceB, idx);
    return PushInt(vm, static_cast<s32>(res));
}

// Validates val in [0, 4] and updates networked int field +0x628 (usable priority).
// @decomp va=0x140d17c30 symbol=SQ_Server_SetBoundedInt4_628 status=cleaned name=SQ_Server_SetBoundedInt4_628 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetBoundedInt4_628(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning(g_ErrBoundedInt4, 4);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x628);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

extern "C" const char g_ErrNonNegInt15DC[];
extern "C" void Entity_AddFlagBit(void* ent, u32 flag);

// Validates val >= 0 and updates networked int field +0x15DC, marking edict dirty if changed.
// @decomp va=0x140d1dd30 symbol=SQ_Server_SetNonNegInt15DC status=cleaned name=SQ_Server_SetNonNegInt15DC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNonNegInt15DC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0)
    {
        ScriptLogWarning(g_ErrNonNegInt15DC, val);
    }
    else
    {
        u8* ent = static_cast<u8*>(raw);
        s32* field = reinterpret_cast<s32*>(ent + 0x15dc);
        if (*field != val)
        {
            MarkEdictChanged(ent);
            *field = val;
        }
    }
    return FinishVoid(vm);
}

// Clears entity flag bit 0x800 (+0xC8) when arg is non-zero, or adds it via Entity_AddFlagBit otherwise.
// @decomp va=0x140d16740 symbol=SQ_Server_ToggleFlag800 status=cleaned name=SQ_Server_ToggleFlag800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_ToggleFlag800(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    if (vm->args[1].integer != 0)
    {
        u32* field = reinterpret_cast<u32*>(ent + 0xc8);
        if (*field & 0x800u)
        {
            u32 nv = *field & ~0x800u;
            if (*field != nv)
            {
                MarkEdictChanged(ent);
                *field = nv;
            }
        }
    }
    else
    {
        Entity_AddFlagBit(ent, 0x800u);
    }
    return FinishVoid(vm);
}

extern "C" const char g_ErrNegFloat224[];
extern "C" u32 g_SubStateOffset;
extern "C" f32 Entity_QueryFloatA(void* ent, s32 a, s32 b, f32 c, f32 d);
extern "C" f32 Entity_QueryFloatB(void* ent, s32 a, s32 b, f32 c, f32 d);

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

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" u8** g_ppGlobalEnts;
extern "C" s32 g_nGlobalEntCount;
extern "C" const char g_ErrEntIndexInvalid[];
extern "C" const char g_ErrBoundedInt8[];

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

// Bounds-checks idx against g_nGlobalEntCount and returns float at entry+0xC88 (or 0.0f with warning).
// @decomp va=0x140e61870 symbol=SQ_Server_GetGlobalEntFloat status=cleaned name=SQ_Server_GetGlobalEntFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetGlobalEntFloat(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 idx = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    f32 val;
    if (idx < 0 || idx >= g_nGlobalEntCount || !g_ppGlobalEnts[idx])
    {
        ScriptLogWarning(g_ErrEntIndexInvalid, idx);
        val = 0.0f;
    }
    else
    {
        val = *reinterpret_cast<f32*>(g_ppGlobalEnts[idx] + 0xc88);
    }
    return PushFloat(vm, val);
}

// Validates val in [0, 8], updates field +0x6EE0, and notifies listener at +0x6EC0 if changed.
// @decomp va=0x140e726f0 symbol=SQ_Server_SetBoundedListener6EE0 status=cleaned name=SQ_Server_SetBoundedListener6EE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetBoundedListener6EE0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 8)
    {
        ScriptLogWarning(g_ErrBoundedInt8, val, 9);
    }
    else
    {
        struct Entity { u8 reserved[0x6ee0]; s32 field; };
        auto* entity = static_cast<Entity*>(raw);
        if (entity->field != val)
        {
            auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x6ec0);
            listener->NetworkStateChanged(&KeepPtr(entity)->field);
            entity->field = val;
        }
    }
    return FinishVoid(vm);
}
