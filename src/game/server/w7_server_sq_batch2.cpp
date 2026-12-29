// @decomp-flags /fp:precise
// Server-side Squirrel entity Vector3 and edict-indexed float getter bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct Vec3 { f32 x, y, z; };

extern "C" void*** g_pEdictFloatServiceA;
extern "C" Vec3 g_CachedEntityVec;
extern "C" void*** g_pEdictFloatServiceB;

static FORCEINLINE s32 PushVec3(VM* vm, const Vec3& v)
{
    Value res;
    f32* dst = reinterpret_cast<f32*>(reinterpret_cast<u8*>(&res) + 4);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    res.type = 0x00040000;
    return Push(vm, res);
}

// Calls entity vfunc +0x4B8 to fetch a Vector3 into a local buffer and pushes it.
// @decomp va=0x140d1b460 symbol=SQ_Server_GetEntityVec4B8 status=cleaned name=SQ_Server_GetEntityVec4B8 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEntityVec4B8(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Vec3 v;
    reinterpret_cast<void(*)(void*, Vec3*)>((*reinterpret_cast<void***>(ent))[0x4b8 / 8])(ent, &v);
    return PushVec3(vm, v);
}

// Calls entity vfunc +0x4A8 to fetch a Vector3, caches it in g_CachedEntityVec, and pushes it.
// @decomp va=0x140d1b8c0 symbol=SQ_Server_GetEntityVec4A8 status=cleaned name=SQ_Server_GetEntityVec4A8 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEntityVec4A8(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Vec3 v;
    Vec3* p = reinterpret_cast<Vec3*(*)(void*, Vec3*)>((*reinterpret_cast<void***>(ent))[0x4a8 / 8])(ent, &v);
    f32 x = p->x;
    g_CachedEntityVec.x = x;
    f32 y = p->y;
    g_CachedEntityVec.y = y;
    f32 z = p->z;
    g_CachedEntityVec.z = z;
    Vec3 tmp = { x, y, z };
    return PushVec3(vm, tmp);
}

// Queries g_pEdictFloatServiceA vfunc +0x70 with the entity's edict index (or 0 if invalid).
// @decomp va=0x140e6fa90 symbol=SQ_Server_GetEdictFloat70 status=cleaned name=SQ_Server_GetEdictFloat70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictFloat70(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32)>((*g_pEdictFloatServiceA)[0x70 / 8])(g_pEdictFloatServiceA, p);
    return Push(vm, res);
}

// Queries g_pEdictFloatServiceA vfunc +0x68(edict, 1) and pushes the float result.
// @decomp va=0x140e6fb60 symbol=SQ_Server_GetEdictFloat68 status=cleaned name=SQ_Server_GetEdictFloat68 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictFloat68(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pEdictFloatServiceA)[0x68 / 8])(g_pEdictFloatServiceA, p, 1);
    return Push(vm, res);
}

// Queries g_pEdictFloatServiceA vfunc +0x60(edict, 1) and pushes the float result.
// @decomp va=0x140e6fc40 symbol=SQ_Server_GetEdictFloat60 status=cleaned name=SQ_Server_GetEdictFloat60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictFloat60(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pEdictFloatServiceA)[0x60 / 8])(g_pEdictFloatServiceA, p, 1);
    return Push(vm, res);
}

// Queries g_pEdictFloatServiceA vfunc +0x50(edict, 0) and pushes the float result.
// @decomp va=0x140e6fd20 symbol=SQ_Server_GetEdictFloat50 status=cleaned name=SQ_Server_GetEdictFloat50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictFloat50(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32, s32)>((*g_pEdictFloatServiceA)[0x50 / 8])(g_pEdictFloatServiceA, p, 0);
    return Push(vm, res);
}

// Queries g_pEdictFloatServiceB vfunc +0x1B0(edict) and pushes the float result.
// @decomp va=0x140e70600 symbol=SQ_Server_GetEdictFloat1B0 status=cleaned name=SQ_Server_GetEdictFloat1B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetEdictFloat1B0(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    Value res;
    res.tag = 0x05000004;
    res.object = nullptr;
    s16 idx = *reinterpret_cast<s16*>(static_cast<u8*>(ent) + 0x58);
    s32 p = (idx != -1) ? static_cast<s32>(idx) : 0;
    res.number = reinterpret_cast<f32(*)(void*, s32)>((*g_pEdictFloatServiceB)[0x1b0 / 8])(g_pEdictFloatServiceB, p);
    return Push(vm, res);
}
