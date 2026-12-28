// @decomp-flags /fp:precise
// Server-side Squirrel networked field setters using inline edict change flags.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct CEdictFlags_NV
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_NV
{
    u8 pad00[0x10];
    f32 curtime;            // +0x10
    u8 pad14[0x64];
    CEdictFlags_NV* m_pEdicts; // +0x78
};

struct CEntInfo_NV
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

struct Vec3_NV { f32 x, y, z; };

extern "C" CGlobals_NV* g_pGlobals_NV;
extern "C" u8* g_pWorldEnt_NV;
extern "C" u8* g_pFlagObj_NV;
extern "C" CEntInfo_NV g_EntList_NV[];
extern "C" void* g_TypeDesc_NV_1;
extern "C" void* g_TypeDesc_NV_2;
extern "C" void* SQ_GetInstance_141056980(VM* vm, const Value* arg, void* typeDesc);
extern "C" void OnProgressMaxChanged_140d0c0c0(void* ent, s32 val);
extern "C" void OnEntityFlagChanged_140b55190(void* ent, bool notify);

static FORCEINLINE void MarkNetworkChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_NV->m_pEdicts->m_Flags[idx], 0x200);
}

static FORCEINLINE void MarkNetworkChangedWithGlobals(u8* ent, CGlobals_NV* g)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g->m_pEdicts->m_Flags[idx], 0x200);
}

template <typename T, size_t FieldOffset>
struct CNetVar_NV
{
    T m_Value;

    FORCEINLINE void Set(T v)
    {
        if (m_Value != v)
        {
            u8* ent = reinterpret_cast<u8*>(this) - FieldOffset;
            s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
            if (idx != -1)
                _InterlockedOr16(&g_pGlobals_NV->m_pEdicts->m_Flags[idx], 0x200);
            m_Value = v;
        }
    }
};

template <typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

template <typename T, size_t FieldOffset>
static FORCEINLINE void SetNetField(void*& raw, T v)
{
    u8* ent = static_cast<u8*>(raw);
    T* f = KeepPtr(reinterpret_cast<T*>(ent + FieldOffset));
    if (*f != v)
    {
        s16 idx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(f) - (FieldOffset - 0x58));
        if (idx != -1)
            _InterlockedOr16(&g_pGlobals_NV->m_pEdicts->m_Flags[idx], 0x200);
        *f = v;
    }
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_NV* info = &g_EntList_NV[h & 0xffffu];
    if (info->m_Serial != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140c84870 symbol=SQ_WorldSetInt_c84870 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldSetInt_c84870(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = g_pWorldEnt_NV;
    s32* field = reinterpret_cast<s32*>(ent + 0xb38);
    if (*field != val)
    {
        MarkNetworkChanged(ent);
        *field = val;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140c84900 symbol=SQ_WorldSetBit_c84900 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldSetBit_c84900(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 bit = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    u8* ent = g_pWorldEnt_NV;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb38);
    s32 nv = old | (1 << bit);
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb38) = nv;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140c8c6d0 symbol=SQ_EntSetCurTime_c8c6d0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetCurTime_c8c6d0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    CGlobals_NV* g = g_pGlobals_NV;
    u8* ent = static_cast<u8*>(raw);
    f32 t = g->curtime;
    if (*reinterpret_cast<f32*>(ent + 0xb10) != t)
    {
        MarkNetworkChangedWithGlobals(ent, g);
        *reinterpret_cast<f32*>(ent + 0xb10) = g->curtime;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140d139b0 symbol=SQ_EntSetIntUncond_d139b0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetIntUncond_d139b0(VM* vm)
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

// @decomp va=0x140d1d8c0 symbol=SQ_EntSetClampedInt_d1d8c0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetClampedInt_d1d8c0(VM* vm)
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

// @decomp va=0x140e61b60 symbol=SQ_WorldSetIntPlus1_e61b60 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldSetIntPlus1_e61b60(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 val = ((arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number)) + 1;
    u8* ent = g_pWorldEnt_NV;
    if (*reinterpret_cast<s32*>(ent + 0xb34) != val)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb34) = val;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140e61bf0 symbol=SQ_WorldClearBit0_e61bf0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldClearBit0_e61bf0(VM* vm)
{
    u8* ent = g_pWorldEnt_NV;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb30);
    s32 nv = old & ~1;
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb30) = nv;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140e61c70 symbol=SQ_WorldSetBit0_e61c70 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldSetBit0_e61c70(VM* vm)
{
    u8* ent = g_pWorldEnt_NV;
    s32 old = *reinterpret_cast<s32*>(ent + 0xb30);
    s32 nv = old | 1;
    if (old != nv)
    {
        MarkNetworkChanged(ent);
        *reinterpret_cast<s32*>(ent + 0xb30) = nv;
    }
    return FinishVoid(vm);
}

// @decomp va=0x140e66210 symbol=SQ_EntSetVec3_e66210 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetVec3_e66210(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3_NV src = *reinterpret_cast<const Vec3_NV*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3_NV* dst = reinterpret_cast<Vec3_NV*>(ent + 0xd58);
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

// @decomp va=0x140e684b0 symbol=SQ_EntSetFloatToInt_e684b0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetFloatToInt_e684b0(VM* vm)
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

// @decomp va=0x140e720d0 symbol=SQ_EntSetVec3_e720d0 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetVec3_e720d0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    u8* ent = static_cast<u8*>(raw);
    const Vec3_NV src = *reinterpret_cast<const Vec3_NV*>(reinterpret_cast<const u8*>(&vm->args[1]) + 4);
    Vec3_NV* dst = reinterpret_cast<Vec3_NV*>(ent + 0x6f24);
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
