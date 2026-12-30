// @decomp-flags /fp:precise

// Server-side Squirrel networked field setters using inline edict flags and change listeners.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x10];
    f32 curtime;            // +0x10
    u8 pad14[0x64];
    CEdictFlags* m_pEdicts; // +0x78
};

struct Vec3 { f32 x, y, z; };

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;
extern "C" u8* g_pWorldEntity;

static FORCEINLINE void MarkNetworkChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pServerGlobals_14D4EC368->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE void MarkNetworkChangedWithGlobals(u8* ent, CGlobalVars* g)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Sets networked int at world+0xB38, marking the world edict dirty if changed.
// @decomp va=0x140c84870 symbol=SQ_World_SetNetIntB38 status=cleaned name=SQ_World_SetNetIntB38 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_SetNetIntB38(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = g_pWorldEntity;
    s32* field = reinterpret_cast<s32*>(ent + 0xb38);
    if (*field != val)
    {
        MarkNetworkChanged(ent);
        *field = val;
    }
    return FinishVoid(vm);
}

// Sets bit `arg` in the networked bitfield at world+0xB38.
// @decomp va=0x140c84900 symbol=SQ_World_SetNetBitB38 status=cleaned name=SQ_World_SetNetBitB38 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_SetNetBitB38(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 bit = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = g_pWorldEntity;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb38);
    s32 nv = old | (1 << bit);
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb38) = nv;
    }
    return FinishVoid(vm);
}

// Stamps g_pServerGlobals_14D4EC368->curtime into networked float at entity+0xB10 if changed.
// @decomp va=0x140c8c6d0 symbol=SQ_Server_StampCurTimeB10 status=cleaned name=SQ_Server_StampCurTimeB10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_StampCurTimeB10(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    CGlobalVars* g = g_pServerGlobals_14D4EC368;
    u8* ent = static_cast<u8*>(raw);
    f32 t = g->curtime;
    if (*reinterpret_cast<f32*>(ent + 0xb10) != t)
    {
        MarkNetworkChangedWithGlobals(ent, g);
        *reinterpret_cast<f32*>(ent + 0xb10) = g->curtime;
    }
    return FinishVoid(vm);
}

// Unconditionally marks the edict dirty and writes the int argument to entity+0x4C4.
// @decomp va=0x140d139b0 symbol=SQ_Server_SetNetInt4C4 status=cleaned name=SQ_Server_SetNetInt4C4 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetInt4C4(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = static_cast<u8*>(raw);
    MarkNetworkChanged(ent);
    *reinterpret_cast<s32*>(ent + 0x4c4) = val;
    return FinishVoid(vm);
}

// Clamps arg to >= -1 and stores it in networked int field entity+0x15E0.
// @decomp va=0x140d1d8c0 symbol=SQ_Server_SetClampedInt15E0 status=cleaned name=SQ_Server_SetClampedInt15E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetClampedInt15E0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 v = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    s32 val = (v > -1) ? v : -1;
    u8* ent = static_cast<u8*>(raw);
    if (*reinterpret_cast<s32*>(ent + 0x15e0) != val)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0x15e0) = val;
    }
    return FinishVoid(vm);
}

// Stores (arg + 1) in networked int field world+0xB34.
// @decomp va=0x140e61b60 symbol=SQ_World_SetNetIntPlusOneB34 status=cleaned name=SQ_World_SetNetIntPlusOneB34 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_SetNetIntPlusOneB34(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = ((arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number)) + 1;
    u8* ent = g_pWorldEntity;
    if (*reinterpret_cast<s32*>(ent + 0xb34) != val)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb34) = val;
    }
    return FinishVoid(vm);
}

// Clears bit 0 of the networked bitfield at world+0xB30.
// @decomp va=0x140e61bf0 symbol=SQ_World_ClearNetBit0B30 status=cleaned name=SQ_World_ClearNetBit0B30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_ClearNetBit0B30(VM* vm)
{
    u8* ent = g_pWorldEntity;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb30);
    s32 nv = old & ~1;
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb30) = nv;
    }
    return FinishVoid(vm);
}

// Sets bit 0 of the networked bitfield at world+0xB30.
// @decomp va=0x140e61c70 symbol=SQ_World_SetNetBit0B30 status=cleaned name=SQ_World_SetNetBit0B30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_World_SetNetBit0B30(VM* vm)
{
    u8* ent = g_pWorldEntity;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb30);
    s32 nv = old | 1;
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb30) = nv;
    }
    return FinishVoid(vm);
}

// Updates networked Vector3 at entity+0xD58 if any component changed.
// @decomp va=0x140e66210 symbol=SQ_Server_SetNetVec3_D58 status=cleaned name=SQ_Server_SetNetVec3_D58 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_D58(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3 src = *reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3* dst = reinterpret_cast<Vec3*>(ent + 0xd58);
    f32 x = src.x, y = src.y, z = src.z;
    if (x != dst->x || y != dst->y || z != dst->z)
    {
        MarkNetworkChanged(ent);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    return FinishVoid(vm);
}

// Truncates numeric arg via unsigned conversion and stores in networked int at entity+0xB50.
// @decomp va=0x140e684b0 symbol=SQ_Server_SetNetUIntB50 status=cleaned name=SQ_Server_SetNetUIntB50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetUIntB50(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    f32 fv = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    s32 val = static_cast<s32>(static_cast<u32>(fv));
    u8* ent = static_cast<u8*>(raw);
    if (*reinterpret_cast<s32*>(ent + 0xb50) != val)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb50) = val;
    }
    return FinishVoid(vm);
}

// Updates networked Vector3 at entity+0x6F24 if any component changed.
// @decomp va=0x140e720d0 symbol=SQ_Server_SetNetVec3_6F24 status=cleaned name=SQ_Server_SetNetVec3_6F24 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetVec3_6F24(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3 src = *reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3* dst = reinterpret_cast<Vec3*>(ent + 0x6f24);
    f32 x = src.x, y = src.y, z = src.z;
    if (x != dst->x || y != dst->y || z != dst->z)
    {
        MarkNetworkChanged(ent);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    return FinishVoid(vm);
}

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

template<size_t ListenerOffset, size_t FieldOffset>
static FORCEINLINE void SetNetworkFloatVal(void* receiver, f32 value)
{
    struct Entity { u8 reserved[FieldOffset]; f32 field; };
    auto* entity = static_cast<Entity*>(receiver);
    if (entity->field != value)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + ListenerOffset);
        listener->NetworkStateChanged(&KeepPtr(entity)->field);
        entity->field = value;
    }
}

// Sets networked float at entity+0x5CA0 to (curtime + arg), notifying listener at +0x5A90 if changed.
// @decomp va=0x140e7ac30 symbol=SQ_Server_SetNetFloatCurTime5CA0 status=cleaned name=SQ_Server_SetNetFloatCurTime5CA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetFloatCurTime5CA0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    f32 delta = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    SetNetworkFloatVal<0x5a90, 0x5ca0>(receiver, delta + g_pServerGlobals_14D4EC368->curtime);
    return FinishVoid(vm);
}
