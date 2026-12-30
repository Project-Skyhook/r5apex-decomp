// @decomp-flags /fp:precise

// Server-side Squirrel entity vector, edict float, timer, basis, and slot query bindings.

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

struct CGlobalVars
{
    u8 pad00[0x28];
    f32 curtime; // +0x28
};

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;
extern "C" Vec3 g_OutVecSlot1;
extern "C" Vec3 g_OutVecSlot2;
extern "C" Vec3 g_OutVecSlot3;

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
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

template<size_t FieldOffset>
static FORCEINLINE void SetVec3NotifyPerAxis(u8* ent, const f32* src)
{
    f32* f = reinterpret_cast<f32*>(ent + FieldOffset);
    f32 vx = src[0];
    if (f[0] != vx)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[0]);
        f[0] = vx;
    }
    f32 vy = src[1];
    if (f[1] != vy)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[1]);
        f[1] = vy;
    }
    f32 vz = src[2];
    if (f[2] != vz)
    {
        u8* base = reinterpret_cast<u8*>(f) - FieldOffset;
        reinterpret_cast<void(*)(void*, void*)>((*reinterpret_cast<void***>(base))[0x868 / 8])(base, &f[2]);
        f[2] = vz;
    }
}

// Updates Vector3 at entity+0x56C, calling NetworkStateChanged (vfunc +0x868) per modified axis.
// @decomp va=0x140e65240 symbol=SQ_Server_SetNetVec3_56C status=cleaned name=SQ_Server_SetNetVec3_56C subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_56C(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const f32* src = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    SetVec3NotifyPerAxis<0x56c>(static_cast<u8*>(raw), src);
    return FinishVoid(vm);
}

// Returns elapsed time inside [start(+0x15B4), end(+0x15B8)] when byte flag +0x499 is clear, else 0.0f.
// @decomp va=0x140d1f300 symbol=SQ_Server_GetWindowElapsed status=cleaned name=SQ_Server_GetWindowElapsed subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetWindowElapsed(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    f32 val;
    if (!ent[0x499])
    {
        f32 now = g_pServerGlobals_14D4EC368->curtime;
        f32 start = *reinterpret_cast<f32*>(ent + 0x15b4);
        f32 end = *reinterpret_cast<f32*>(ent + 0x15b8);
        if (now >= start && now <= end)
            val = (start > now) ? 0.0f : (now - start);
        else
            val = 0.0f;
    }
    else
    {
        val = 0.0f;
    }
    return PushFloat(vm, val);
}

// Queries entity vfunc +0x4E0 for its first basis vector (slot 1) and pushes it.
// @decomp va=0x140d1c200 symbol=SQ_Server_GetBasisVec1 status=cleaned name=SQ_Server_GetBasisVec1 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec1(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, &g_OutVecSlot1, nullptr, nullptr);
    return PushVec3(vm, g_OutVecSlot1);
}

// Queries entity vfunc +0x4E0 for its third basis vector (slot 3) and pushes it.
// @decomp va=0x140d1c040 symbol=SQ_Server_GetBasisVec3 status=cleaned name=SQ_Server_GetBasisVec3 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec3(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, nullptr, &g_OutVecSlot3);
    return PushVec3(vm, g_OutVecSlot3);
}

// Queries entity vfunc +0x4E0 for its second basis vector (slot 2) and pushes it.
// @decomp va=0x140d1c120 symbol=SQ_Server_GetBasisVec2 status=cleaned name=SQ_Server_GetBasisVec2 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetBasisVec2(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    reinterpret_cast<void(*)(void*, Vec3*, Vec3*, Vec3*)>((*reinterpret_cast<void***>(raw))[0x4e0 / 8])(raw, nullptr, &g_OutVecSlot2, nullptr);
    return PushVec3(vm, g_OutVecSlot2);
}

// Returns int at +0x300 when mode at +0x2F8 equals 1, otherwise -1.
// @decomp va=0x140d1a650 symbol=SQ_Server_GetMode1Value status=cleaned name=SQ_Server_GetMode1Value subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetMode1Value(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (*reinterpret_cast<s32*>(ent + 0x2f8) != 1)
        val = -1;
    else
        val = *reinterpret_cast<s32*>(ent + 0x300);
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// Returns int at +0x2FC when mode at +0x2F8 equals 0, otherwise -1.
// @decomp va=0x140d1a730 symbol=SQ_Server_GetMode0Value status=cleaned name=SQ_Server_GetMode0Value subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetMode0Value(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    s32 val;
    if (*reinterpret_cast<s32*>(ent + 0x2f8) != 0)
        val = -1;
    else
        val = *reinterpret_cast<s32*>(ent + 0x2fc);
    Value res = {};
    res.tag = 0x05000002;
    res.integer = val;
    return Push(vm, res);
}

// Returns max(0.0f, end(+0x15B8) - curtime).
// @decomp va=0x140d1f3e0 symbol=SQ_Server_GetWindowTimeLeft status=cleaned name=SQ_Server_GetWindowTimeLeft subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetWindowTimeLeft(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    f32 now = g_pServerGlobals_14D4EC368->curtime;
    f32 end = *reinterpret_cast<f32*>(static_cast<u8*>(raw) + 0x15b8);
    f32 left;
    if (now > end)
        left = 0.0f;
    else
        left = end - now;
    return PushFloat(vm, left);
}

extern "C" void Entity_GetNamedVec3(Vec3* out, void* a, void* b, void* c);
extern "C" void Entity_GetVec3ByFloat(void* ent, Vec3* out, f32 arg);

// Resolves a Vector3 by string key using entity sub-pointers (+0x5F08, *+0x5F10).
// @decomp va=0x140e75230 symbol=SQ_Server_GetNamedVec3 status=cleaned name=SQ_Server_GetNamedVec3 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetNamedVec3(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    void* a = *reinterpret_cast<void**>(ent + 0x5f08);
    void* b = **reinterpret_cast<void***>(ent + 0x5f10);
    const char* name = reinterpret_cast<const char*>(vm->args[1].object) + 0x40;
    Vec3 out;
    Entity_GetNamedVec3(&out, a, b, const_cast<char*>(name));
    return PushVec3(vm, out);
}

// Computes and pushes a Vector3 parameterized by a single float argument.
// @decomp va=0x140c87a60 symbol=SQ_Server_GetVec3ByFloat status=cleaned name=SQ_Server_GetVec3ByFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetVec3ByFloat(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 fv = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    Vec3 out;
    Entity_GetVec3ByFloat(raw, &out, fv);
    return PushVec3(vm, out);
}

extern "C" const char g_ErrSlotAOutOfRange[];
extern "C" const char g_ErrSlotBOutOfRange[];
extern "C" const char g_ErrSlotCNegative[];

extern "C" bool Entity_CheckSlotA(void* ent, s32 slot);
extern "C" bool Entity_CheckSlotB(void* ent, s32 slot);
extern "C" bool Entity_CheckSlotC(void* ent, s32 slot);
extern "C" void ScriptLogWarning(const char* fmt, ...);

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Validates slot in [0, 2] and returns Entity_CheckSlotA(ent, slot) (or false with warning).
// @decomp va=0x140d20c00 symbol=SQ_Server_CheckSlotA status=cleaned name=SQ_Server_CheckSlotA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotA(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        ScriptLogWarning(g_ErrSlotAOutOfRange);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotA(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}

// Validates slot in [0, 2] and returns Entity_CheckSlotB(ent, slot) (or false with warning).
// @decomp va=0x140d20d40 symbol=SQ_Server_CheckSlotB status=cleaned name=SQ_Server_CheckSlotB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotB(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        ScriptLogWarning(g_ErrSlotBOutOfRange);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotB(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}

// Validates slot >= 0 and returns Entity_CheckSlotC(ent, slot) (or false with warning).
// @decomp va=0x140d1dea0 symbol=SQ_Server_CheckSlotC status=cleaned name=SQ_Server_CheckSlotC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (slot < 0)
    {
        ScriptLogWarning(g_ErrSlotCNegative);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotC(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}
