// @decomp-flags /fp:precise
// Server-side Squirrel string, entity, float, flag, and vector bindings.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct Vec3_SB6 { f32 x, y, z; };

struct CEntInfo_SB6
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_SB6 g_EntList_SB6[];
extern "C" const char g_Empty_d1cbd0[];
extern "C" const char g_Err_d15390[];
extern "C" const char g_Err_d15fb0[];
extern "C" const char g_Err_c8ad20[];
extern "C" Vec3_SB6 g_ZeroVec_c8ad20;
extern "C" u32 g_Off_e7a5d0;
extern "C" u8 g_TypeDesc_e738c0[];

extern "C" void SQ_PushString_141061B50(VM* vm, const char* s, s32 len);
extern "C" void SQ_PushEntity_140B38440(VM* vm, void* ent);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void* SQ_GetInstance_141056980(VM* vm, const Value* arg, void* typeDesc);
extern "C" void SetVec3_140db85c0(void* ent, const Vec3_SB6* v);
extern "C" void SetFlags_140b72a90(void* sub, u32 flags);
extern "C" f32 QueryFloatA_140e18880(void* ent, s32 a, s32 b, f32 c, f32 d);
extern "C" f32 QueryFloatB_140e187d0(void* ent, s32 a, s32 b, f32 c, f32 d);

static FORCEINLINE void* Resolve_SB6(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_SB6* info = &g_EntList_SB6[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

static FORCEINLINE s32 FinishVoid_SB6(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne_SB6(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushFloat_SB6(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3_SB6(VM* vm, const Vec3_SB6& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// @decomp va=0x140e7a5d0 symbol=SQ_GetFlag6544_e7a5d0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetFlag6544_e7a5d0(VM* vm)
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
        s32 st = *reinterpret_cast<s32*>(sub + g_Off_e7a5d0);
        res = (st == 1 || st == 3) ? *reinterpret_cast<const bool*>(ent + 0x6544) : false;
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne_SB6(vm);
}

// @decomp va=0x140d15390 symbol=SQ_SetNonNegFloat_d15390 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetNonNegFloat_d15390(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 v = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    if (v < 0.0f)
        LogWarning_1408ddb70(g_Err_d15390);
    else
        *reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x224) = v;
    return FinishVoid_SB6(vm);
}

// @decomp va=0x140e66da0 symbol=SQ_QueryFloatA_e66da0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_QueryFloatA_e66da0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value* args = vm->args;
    f32 a4 = (args[4].type == 0x05000004) ? args[4].number : static_cast<f32>(args[4].integer);
    f32 a3 = (args[3].type == 0x05000004) ? args[3].number : static_cast<f32>(args[3].integer);
    s32 a2 = (args[2].type == 0x05000002) ? args[2].integer : static_cast<s32>(args[2].number);
    s32 a1 = (args[1].type == 0x05000002) ? args[1].integer : static_cast<s32>(args[1].number);
    return PushFloat_SB6(vm, QueryFloatA_140e18880(raw, a1, a2, a3, a4));
}

// @decomp va=0x140e66eb0 symbol=SQ_QueryFloatB_e66eb0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_QueryFloatB_e66eb0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value* args = vm->args;
    f32 a4 = (args[4].type == 0x05000004) ? args[4].number : static_cast<f32>(args[4].integer);
    f32 a3 = (args[3].type == 0x05000004) ? args[3].number : static_cast<f32>(args[3].integer);
    s32 a2 = (args[2].type == 0x05000002) ? args[2].integer : static_cast<s32>(args[2].number);
    s32 a1 = (args[1].type == 0x05000002) ? args[1].integer : static_cast<s32>(args[1].number);
    return PushFloat_SB6(vm, QueryFloatB_140e187d0(raw, a1, a2, a3, a4));
}
