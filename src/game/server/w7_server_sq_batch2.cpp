// @decomp-flags /fp:precise
// Server-side Squirrel entity getters, setters, and edict-indexed bindings.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct Vec3_SQ2 { f32 x, y, z; };

struct CEntInfo_SQ2
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_SQ2 g_EntList_SQ2[];
extern "C" void*** g_pObj_14d4ec3a0;
extern "C" Vec3_SQ2 g_LastVec_140d1b8c0;
extern "C" void*** g_pObj_14d4ec388;

static FORCEINLINE s32 FinishCount_SQ2(VM* vm, s32 count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 PushVec3_SQ2(VM* vm, const Vec3_SQ2& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

static FORCEINLINE void* ResolveEHandle_SQ2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_SQ2* info = &g_EntList_SQ2[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

// @decomp va=0x140d1b460 symbol=SQ_W7_140d1b460 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140d1b460(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Vec3_SQ2 v;
    reinterpret_cast<void(*)(void*, Vec3_SQ2*)>((*reinterpret_cast<void***>(ent))[0x4b8 / 8])(ent, &v);
    return PushVec3_SQ2(vm, v);
}

// @decomp va=0x140d1b8c0 symbol=SQ_W7_140d1b8c0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140d1b8c0(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Vec3_SQ2 v;
    Vec3_SQ2* p = reinterpret_cast<Vec3_SQ2*(*)(void*, Vec3_SQ2*)>((*reinterpret_cast<void***>(ent))[0x4a8 / 8])(ent, &v);
    f32 x = p->x;
    g_LastVec_140d1b8c0.x = x;
    f32 y = p->y;
    g_LastVec_140d1b8c0.y = y;
    f32 z = p->z;
    g_LastVec_140d1b8c0.z = z;
    Vec3_SQ2 tmp = { x, y, z };
    return PushVec3_SQ2(vm, tmp);
}

// @decomp va=0x140e6fa90 symbol=SQ_W7_140e6fa90 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140e6fa90(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32)>((*g_pObj_14d4ec3a0)[0x70 / 8])(g_pObj_14d4ec3a0, p);
    return Push(vm, res);
}

// @decomp va=0x140e6fb60 symbol=SQ_W7_140e6fb60 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140e6fb60(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pObj_14d4ec3a0)[0x68 / 8])(g_pObj_14d4ec3a0, p, 1);
    return Push(vm, res);
}

// @decomp va=0x140e6fc40 symbol=SQ_W7_140e6fc40 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140e6fc40(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pObj_14d4ec3a0)[0x60 / 8])(g_pObj_14d4ec3a0, p, 1);
    return Push(vm, res);
}

// @decomp va=0x140e6fd20 symbol=SQ_W7_140e6fd20 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140e6fd20(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pObj_14d4ec3a0)[0x50 / 8])(g_pObj_14d4ec3a0, p, 0);
    return Push(vm, res);
}

// @decomp va=0x140e70600 symbol=SQ_W7_140e70600 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_W7_140e70600(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32)>((*g_pObj_14d4ec388)[0x1b0 / 8])(g_pObj_14d4ec388, p);
    return Push(vm, res);
}
