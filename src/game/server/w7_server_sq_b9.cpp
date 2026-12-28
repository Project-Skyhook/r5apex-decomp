// @decomp-flags /fp:precise
// Server-side Squirrel global table, array, edict, and state bindings.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct Vec3_SB9 { f32 x, y, z; };

struct VecTableA_SB9
{
    u8 pad00[0x1048];
    u8* m_pItems;   // +0x1048 (stride 0x14)
    s32 m_nCount;   // +0x1050
};

struct VecEntry64_SB9
{
    Vec3_SB9 v;
    u8 pad0c[0x34];
}; // 0x40

struct NetworkChangeListener_SB9
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" VecTableA_SB9* g_pVecTbl_d25860;
extern "C" Vec3_SB9 g_ZeroVec_d25860;
extern "C" const char g_Err_d25860[];

extern "C" VecEntry64_SB9 g_VecTbl_d25220[];
extern "C" Vec3_SB9 g_ZeroVec_d25220;
extern "C" const char g_Err_d25220[];

extern "C" VecEntry64_SB9 g_VecTbl_d25320[];
extern "C" Vec3_SB9 g_ZeroVec_d25320;
extern "C" const char g_Err_d25320[];

extern "C" u8** g_ppEnts_e61870;
extern "C" s32 g_nEnts_e61870;
extern "C" const char g_Err_e61870[];

extern "C" const char g_Err_e7a9b0[];
extern "C" const char g_Err_d19730[];
extern "C" const char g_Err_e69850[];
extern "C" const char g_Empty_e69850[];
extern "C" void*** g_pObj_e69850;
extern "C" const char g_Err_e726f0[];
extern "C" u8* g_pActive_d25600;
extern "C" const char g_Err_d25600[];
extern "C" void*** g_pObj_e712a0;

extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

template<typename T>
static FORCEINLINE T* KeepPtr_SB9(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE s32 FinishVoid_SB9(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne_SB9(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_SB9(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat_SB9(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3_SB9(VM* vm, const Vec3_SB9& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// @decomp va=0x140e61870 symbol=SQ_GetGlobalEntFloat_e61870 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetGlobalEntFloat_e61870(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 idx = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    f32 val;
    if (idx < 0 || idx >= g_nEnts_e61870 || !g_ppEnts_e61870[idx])
    {
        LogWarning_1408ddb70(g_Err_e61870, idx);
        val = 0.0f;
    }
    else
    {
        val = *reinterpret_cast<f32*>(g_ppEnts_e61870[idx] + 0xc88);
    }
    return PushFloat_SB9(vm, val);
}

// @decomp va=0x140e726f0 symbol=SQ_SetBoundedListener8_e726f0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetBoundedListener8_e726f0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 8)
    {
        LogWarning_1408ddb70(g_Err_e726f0, val, 9);
    }
    else
    {
        struct Entity { u8 reserved[0x6ee0]; s32 field; };
        auto* entity = static_cast<Entity*>(raw);
        if (entity->field != val)
        {
            auto* listener = reinterpret_cast<NetworkChangeListener_SB9*>(entity->reserved + 0x6ec0);
            listener->NetworkStateChanged(&KeepPtr_SB9(entity)->field);
            entity->field = val;
        }
    }
    return FinishVoid_SB9(vm);
}
