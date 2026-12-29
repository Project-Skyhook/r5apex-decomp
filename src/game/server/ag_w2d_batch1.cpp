// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2D server_and_world (< 400 B) exact matches: entity setters, netvars, spawn points, and AI path nodes.

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace AgW2DBatch1
{

struct Vec3
{
    float x;
    float y;
    float z;
};

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    u8* pEdicts; // +0x78
};

struct NetVarEntry
{
    u8 pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 pad14[0x0C];
};
static_assert(sizeof(NetVarEntry) == 0x20, "NetVarEntry stride");

struct HintData
{
    const char* m_pszName; // +0x00
    Vec3 m_vecOrigin;      // +0x08
    u16 m_nType;           // +0x14
    u16 pad16;
    s32 m_nNode;           // +0x18
    u8 pad1C[0x34];
};
static_assert(sizeof(HintData) == 0x50, "HintData size");

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern NetVarEntry g_NetVars_169509820[];
    extern void* g_pNetVarMgr_1695075E8;

    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void Warning_1408DDB70(const char* fmt, ...);
    void Error_140464C60(const char* fmt, ...);
    bool FindNetVar_140C197B0(const char* name, s32* outIdx);
    void CalcAbsOrigin_140D00790(u8* ent);
    void SpawnPointBase_140E157F0(u8* self);
    void CreateHint_140EFBE70(HintData* data, s32 a, s32 b);
    void* PathNodeCtor_140F29B50(void* mem, s32 idx, const Vec3* pos, float yaw);
}

static __forceinline IMemAlloc* EnsureMemAlloc()
{
    IMemAlloc* p = g_pMemAlloc_14D40B538;
    if (!p)
    {
        p = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = p;
    }
    return p;
}

static __forceinline bool IsFiniteFloat(float v)
{
    u32 bits = *reinterpret_cast<const u32*>(&v);
    return (bits & 0x7F800000u) != 0x7F800000u;
}

static __forceinline void MarkDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(idx) * 2 + 0x40),
            0x200);
    }
}

// @decomp va=0x140c24c40 size=265 status=cleaned symbol=SetRollParams_140C24C40
extern "C" DECOMP_NOINLINE void SetRollParams_140C24C40(u8* ent, float strength, float rollMax, float lookAhead)
{
    if (!IsFiniteFloat(strength))
    {
        Warning_1408DDB70("Roll strength needs to be a valid number.");
        return;
    }
    if (!IsFiniteFloat(rollMax))
    {
        Warning_1408DDB70("Roll max needs to be a valid number.");
        return;
    }
    if (rollMax <= 0.0f)
    {
        Warning_1408DDB70("Roll max needs to be a positive number.");
        return;
    }
    if (!IsFiniteFloat(*reinterpret_cast<float*>(ent + 0x1584)))
    {
        Warning_1408DDB70("Look ahead distance needs to be a valid number.");
        return;
    }
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1580) = strength;
    _ReadWriteBarrier();
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1584) = lookAhead;
    _ReadWriteBarrier();
    MarkDirty(ent);
    *reinterpret_cast<float*>(ent + 0x1588) = rollMax;
}

// @decomp va=0x140c19a00 size=126 status=cleaned symbol=GetNetVarBool_140C19A00
extern "C" DECOMP_NOINLINE bool GetNetVarBool_140C19A00(const char* name)
{
    s32 idx;
    if (!FindNetVar_140C197B0(name, &idx))
        return false;
    bool res = false;
    if (g_NetVars_169509820[idx].m_nType != 0)
    {
        Warning_1408DDB70("Network var \"%s\" is not a bool", name);
    }
    else
    {
        using GetBoolFn = bool (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetBoolFn**>(g_pNetVarMgr_1695075E8))[0x8C8 / 8](
            g_pNetVarMgr_1695075E8, g_NetVars_169509820[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x140c19a80 size=128 status=cleaned symbol=GetNetVarTime_140C19A80
extern "C" DECOMP_NOINLINE float GetNetVarTime_140C19A80(const char* name)
{
    s32 idx;
    if (!FindNetVar_140C197B0(name, &idx))
        return 0.0f;
    float res = 0.0f;
    if (g_NetVars_169509820[idx].m_nType != 6)
    {
        Warning_1408DDB70("Network var \"%s\" is not a time", name);
    }
    else
    {
        using GetTimeFn = float (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetTimeFn**>(g_pNetVarMgr_1695075E8))[0x8E0 / 8](
            g_pNetVarMgr_1695075E8, g_NetVars_169509820[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x140cde900 size=96 status=cleaned symbol=RecordSlotOrigin_140CDE900
extern "C" DECOMP_NOINLINE void RecordSlotOrigin_140CDE900(u8* self, s32 idx, s32 val)
{
    s64 i = idx;
    *reinterpret_cast<s32*>(self + i * 4 + 0x17AC) = val;
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    Vec3* dst = reinterpret_cast<Vec3*>(self + i * 12 + 0x17C0);
    Vec3* src = reinterpret_cast<Vec3*>(self + 0x450);
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// @decomp va=0x140e190f0 size=144 status=cleaned symbol=CNPCProwlerSpawnPoint_vfunc_29_140E190F0
extern "C" DECOMP_NOINLINE void CNPCProwlerSpawnPoint_vfunc_29_140E190F0(u8* self)
{
    SpawnPointBase_140E157F0(self);
    HintData hint;
    memset(&hint, 0, sizeof(hint));
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    hint.m_vecOrigin.x = *reinterpret_cast<float*>(self + 0x450);
    hint.m_vecOrigin.y = *reinterpret_cast<float*>(self + 0x454);
    hint.m_vecOrigin.z = *reinterpret_cast<float*>(self + 0x458);
    hint.m_nType = 0x67;
    hint.m_pszName = "hint_prowler_spawn";
    hint.m_nNode = -1;
    CreateHint_140EFBE70(&hint, 0, 0);
}

// @decomp va=0x140f1cf70 size=300 status=cleaned symbol=CAI_Network_AddPathNode_140F1CF70
extern "C" DECOMP_NOINLINE void* CAI_Network_AddPathNode_140F1CF70(u8* self, const Vec3* pos, float yaw)
{
    void** nodes = *reinterpret_cast<void***>(self + 0x1070);
    if (!nodes || !nodes[0])
    {
        if (nodes)
            EnsureMemAlloc()->Free(nodes);
        *reinterpret_cast<void**>(self + 0x1070) = EnsureMemAlloc()->Alloc(0xFA00);
    }
    if (*reinterpret_cast<s32*>(self + 0x1068) >= 0x1F40)
    {
        Error_140464C60("Too many path nodes in map (more than %d)\n", 0x1F40);
        return nullptr;
    }
    void* mem = EnsureMemAlloc()->Alloc(0xA8);
    void* node = mem ? PathNodeCtor_140F29B50(mem, *reinterpret_cast<s32*>(self + 0x1068), pos, yaw) : nullptr;
    s64 idx = *reinterpret_cast<s32*>(self + 0x1068);
    (*reinterpret_cast<void***>(self + 0x1070))[idx] = node;
    idx = *reinterpret_cast<s32*>(self + 0x1068);
    *reinterpret_cast<s32*>(self + 0x1068) = static_cast<s32>(idx + 1);
    return (*reinterpret_cast<void***>(self + 0x1070))[idx];
}

} // namespace AgW2DBatch1