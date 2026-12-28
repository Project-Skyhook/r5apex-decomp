// @decomp-flags /fp:precise
// Server-side Squirrel entity array, packed field, and vector query bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct Vec3_SB7 { f32 x, y, z; };

struct CEntInfo_SB7
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

struct ItemDefEntry_SB7
{
    u8 pad00[0x10];
    u8* m_pDesc; // +0x10
    u64 pad18;
}; // 0x18

extern "C" CEntInfo_SB7 g_EntList_SB7[];
extern "C" ItemDefEntry_SB7* g_pItemDefs_d20f70;
extern "C" const char g_Err_d160e0[];
extern "C" const char g_Err_d15ec0[];
extern "C" const char g_Err_d161e0[];
extern "C" const char g_Err_d162d0[];
extern "C" const f32 g_Scale_d160e0;
extern "C" const f32 g_Div_d160e0;

extern "C" void SQ_PushEntity_140B38440(VM* vm, void* ent);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" void GetVec_1408eb7c0(Vec3_SB7* out, void* a, void* b, void* c);
extern "C" void GetVec_140c2e7a0(void* ent, Vec3_SB7* out, f32 arg);

static FORCEINLINE void* Resolve_SB7(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_SB7* info = &g_EntList_SB7[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

static FORCEINLINE s32 FinishOne_SB7(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushInt_SB7(VM* vm, s32 v)
{
    Value res = {};
    res.tag = 0x05000002;
    res.integer = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushFloat_SB7(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

static FORCEINLINE s32 PushVec3_SB7(VM* vm, const Vec3_SB7& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// @decomp va=0x140e75230 symbol=SQ_GetNamedVec_e75230 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetNamedVec_e75230(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    void* a = *reinterpret_cast<void**>(ent + 0x5f08);
    void* b = **reinterpret_cast<void***>(ent + 0x5f10);
    const char* name = reinterpret_cast<const char*>(vm->args[1].object) + 0x40;
    Vec3_SB7 out;
    GetVec_1408eb7c0(&out, a, b, const_cast<char*>(name));
    return PushVec3_SB7(vm, out);
}

// @decomp va=0x140c87a60 symbol=SQ_GetFloatVec_c87a60 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetFloatVec_c87a60(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 fv = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    Vec3_SB7 out;
    GetVec_140c2e7a0(raw, &out, fv);
    return PushVec3_SB7(vm, out);
}
