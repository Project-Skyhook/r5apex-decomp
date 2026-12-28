// @decomp-flags /fp:precise
// Shared weapon Squirrel networked setters and property getters.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_WSB2
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_WSB2
{
    u8 pad00[0x40];
    s32 tickcount;              // +0x40
    f32 interval_per_tick;      // +0x44
    u8 pad48[0x30];
    CEdictFlags_WSB2* m_pEdicts; // +0x78
};

struct NetworkChangeListener_WSB2
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" CGlobals_WSB2* g_pGlobals_WSB2;

template<typename T>
static FORCEINLINE T* KeepPtr_WSB2(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE void MarkChanged_WSB2(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_WSB2->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid_WSB2(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_WSB2(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat_WSB2(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

// @decomp va=0x141036ff0 symbol=SQ_OrNetFlags_1036ff0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_OrNetFlags_1036ff0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 bits = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0x5b4);
    s32 nv = *field | bits;
    if (*field != nv)
    {
        MarkChanged_WSB2(ent);
        *field = nv;
    }
    return FinishVoid_WSB2(vm);
}

// @decomp va=0x1410276c0 symbol=SQ_ResetNetIntNeg1_10276c0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_ResetNetIntNeg1_10276c0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0x122c);
    if (*field != -1)
    {
        MarkChanged_WSB2(ent);
        *field = -1;
    }
    return FinishVoid_WSB2(vm);
}

// @decomp va=0x141037e70 symbol=SQ_SetNetInt_1037e70 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetNetInt_1037e70(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = static_cast<u8*>(raw);
    s32* field = reinterpret_cast<s32*>(ent + 0xb40);
    if (*field != val)
    {
        MarkChanged_WSB2(ent);
        *field = val;
    }
    return FinishVoid_WSB2(vm);
}

// @decomp va=0x141026690 symbol=SQ_SyncNetInt_1026690 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SyncNetInt_1026690(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32* dst = reinterpret_cast<s32*>(ent + 0x1580);
    s32* src = reinterpret_cast<s32*>(ent + 0x1b48);
    if (*dst != *src)
    {
        MarkChanged_WSB2(ent);
        *dst = *src;
    }
    return FinishVoid_WSB2(vm);
}

// @decomp va=0x140fe26f0 symbol=SQ_GetTickDeltaSec_fe26f0 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetTickDeltaSec_fe26f0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    CGlobals_WSB2* g = g_pGlobals_WSB2;
    f32 sec = static_cast<f32>(*reinterpret_cast<s32*>(ent + 0x23c4) - g->tickcount) * g->interval_per_tick;
    return PushFloat_WSB2(vm, sec);
}

// @decomp va=0x141027130 symbol=SQ_GetSubInt264_1027130 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetSubInt264_1027130(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(raw) + 0x15a8);
    return PushInt_WSB2(vm, *reinterpret_cast<s32*>(sub + 0x264));
}

// @decomp va=0x141027c70 symbol=SQ_GetSubInt268_1027c70 status=matched subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_GetSubInt268_1027c70(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* sub = *reinterpret_cast<u8**>(static_cast<u8*>(raw) + 0x15a8);
    return PushInt_WSB2(vm, *reinterpret_cast<s32*>(sub + 0x268));
}
