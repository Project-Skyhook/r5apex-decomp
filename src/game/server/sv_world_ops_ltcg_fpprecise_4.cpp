// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from sv_world_ops_ltcg_fpprecise_4.cpp ---
namespace ag_u0 {
// LTCG server KeyValues handlers using V_stricmp and wildcard class matching.


namespace AgW2BWorldKvLtcg
{
struct EdictTable
{
    u8 pad00[0x40];
    s16 m_flags[1];             // +0x40
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    EdictTable* m_pEdicts;      // +0x78
};

struct WorldItemEnt
{
    u8 pad00[0x11f0];
    s32 m_nType;                // +0x11f0
};

struct EnvSoundscapeEnt
{
    u8 pad00[0xb40];
    const char* m_pszName;      // +0xb40
};

struct ClassNameEnt
{
    u8 pad00[0x78];
    const char* m_pszClass;     // +0x78
};

struct ShieldPropEnt
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0x12d6];
    u8 m_nColorId;              // +0x1330
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern u8 g_StrPool_1657893A8[];

    s32 Atoi_1411ADD80(const char* s);
    bool BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
    const char* InternString_14047BDA0(void* pool, const char* s);
    void Warning_1408DDB70(const char* fmt, ...);
}

static __forceinline void MarkEdictOr(s16 idx, s16 bit)
{
    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals_14D4EC368->m_pEdicts->m_flags[idx]), bit);
}

static DECOMP_NOINLINE bool NamesMatch_Stub(const char* pattern, const char* text)
{
    while (*text)
    {
        u8 pc = static_cast<u8>(*pattern);
        if (!pc)
            break;
        u8 tc = static_cast<u8>(*text);
        if (tc != pc)
        {
            u8 tl = (static_cast<u8>(tc - 'A') <= 25u) ? (tc + 32u) : tc;
            u8 pl = (static_cast<u8>(pc - 'A') <= 25u) ? (pc + 32u) : pc;
            if (tl != pl)
                break;
        }
        ++text;
        ++pattern;
    }
    while (*pattern == '*')
        ++pattern;
    if (!*pattern)
        return *text == '\0';
    while (*text)
    {
        if (NamesMatch_Stub(pattern, text))
            return true;
        ++text;
    }
    return false;
}

static __forceinline const char* AllocPooledString(const char* s)
{
    if (s && *s)
    {
        const char* interned = InternString_14047BDA0(g_StrPool_1657893A8, s);
        if (interned && *interned)
            return interned;
    }
    return nullptr;
}

static DECOMP_NOINLINE s32 StrCmp_Stub(const char* s1, const char* s2)
{
    while (true)
    {
        u32 c1 = static_cast<u8>(*s1);
        u32 c2 = static_cast<u8>(*s2);
        if (c1 != c2)
        {
            if (c2 == 0)
                return static_cast<s32>(c1 - c2);
            u32 l1 = (c1 - 0x41u <= 0x19u) ? (c1 + 0x20u) : c1;
            u32 l2 = (c2 - 0x41u <= 0x19u) ? (c2 + 0x20u) : c2;
            if (l1 != l2)
                return static_cast<s32>(l1 - l2);
        }
        else if (c1 == 0)
        {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

// @decomp va=0x140d65cd0 size=89 symbol=CWorldItem_vfunc_27_140D65CD0 status=cleaned name=CWorldItem::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CWorldItem_vfunc_27_140D65CD0(WorldItemEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "type") == 0)
    {
        self->m_nType = Atoi_1411ADD80(val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140d03da0 size=94 symbol=SharedIgnoreMinsMaxs_140D03DA0 status=cleaned name=shared_vfunc_d03da0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SharedIgnoreMinsMaxs_140D03DA0(void* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "mins") == 0 || StrCmp_Stub(key, "maxs") == 0)
        return true;
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140e07f40 size=119 symbol=CEnvSoundscapeTriggerable_vfunc_27_140E07F40 status=cleaned name=CEnvSoundscapeTriggerable::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CEnvSoundscapeTriggerable_vfunc_27_140E07F40(EnvSoundscapeEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "soundscape") == 0)
    {
        self->m_pszName = AllocPooledString(val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140deffc0 size=137 symbol=SharedIgnoreOverrideHealth_140DEFFC0 status=cleaned name=shared_vfunc_deffc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SharedIgnoreOverrideHealth_140DEFFC0(ClassNameEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "health") == 0)
    {
        const char* cls = self->m_pszClass;
        const char* phys = "prop_physics_override";
        const char* dyn = "prop_dynamic_override";
        bool isPhys = (cls == phys) || (cls && NamesMatch_Stub(phys, cls));
        if (!isPhys)
        {
            bool isDyn = (cls == dyn) || (cls && NamesMatch_Stub(dyn, cls));
            if (!isDyn)
                return true;
        }
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140dfc380 size=174 symbol=CShieldProp_vfunc_27_140DFC380 status=cleaned name=CShieldProp::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CShieldProp_vfunc_27_140DFC380(ShieldPropEnt* self, const char* key, const char* val)
{
    if (StrCmp_Stub(key, "impacteffectcolorid") == 0)
    {
        s32 colorId = Atoi_1411ADD80(val);
        if (colorId < 0 || static_cast<u32>(colorId) > 255u)
            Warning_1408DDB70("The specified colorID is out of range ( 0 to %d ). If you would like to use more than %d colors, please increase COLORPALETTE_COLORID_BITS.", 255, 255);
        u8 v = static_cast<u8>(Atoi_1411ADD80(val));
        if (self->m_nColorId != v)
        {
            if (self->m_nEdict != -1)
                MarkEdictOr(self->m_nEdict, 0x200);
            self->m_nColorId = v;
        }
        return true;
    }
    return SharedIgnoreOverrideHealth_140DEFFC0(reinterpret_cast<ClassNameEnt*>(self), key, val);
}

extern "C" __declspec(dllexport) bool _keep_kv_ltcg(
    WorldItemEnt* w, EnvSoundscapeEnt* es, ClassNameEnt* cn, ShieldPropEnt* sp,
    const char* k, const char* v)
{
    return CWorldItem_vfunc_27_140D65CD0(w, k, v)
        && SharedIgnoreMinsMaxs_140D03DA0(w, k, v)
        && CEnvSoundscapeTriggerable_vfunc_27_140E07F40(es, k, v)
        && SharedIgnoreOverrideHealth_140DEFFC0(cn, k, v)
        && CShieldProp_vfunc_27_140DFC380(sp, k, v);
}

} // namespace AgW2BWorldKvLtcg
} // namespace ag_u0

// --- Merged from sv_world_ops_ltcg_fpprecise_5.cpp ---
namespace ag_u1 {
// LTCG server entity converted abs/local angle setters.


namespace AgW2BWorldLtcg
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct OriginEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x630];
    u8 m_bUseAdvancedOrigin;    // +0x638
};

extern "C"
{
    void SetAbsAnglesSimple_140D018F0(OriginEnt* self, const Vector* ang);
    void SetLocalAnglesSimple_140D02300(OriginEnt* self, const Vector* ang);
}

static DECOMP_NOINLINE void ConvertVecA_Stub(const Vector* in, Vector* out)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static DECOMP_NOINLINE void ConvertVecB_Stub(const Vector* in, const void* extra, Vector* out)
{
    const Vector* b = static_cast<const Vector*>(extra);
    out->x = in->y * b->z - in->z * b->y;
    out->y = in->z * b->x - in->x * b->z;
    out->z = in->x * b->y - in->y * b->x;
}

typedef void (*FnSetOrigin)(void*, const Vector*, void*, void*, u8, u8, u8, u8);

// @decomp va=0x140d05cf0 size=95 symbol=SetAbsAnglesConvertA_140D05CF0 status=cleaned name=sub_140d05cf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsAnglesConvertA_140D05CF0(OriginEnt* self, const Vector* in)
{
    Vector ang;
    ConvertVecA_Stub(in, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 0, 0, 1);
    else
        SetAbsAnglesSimple_140D018F0(self, &ang);
}

// @decomp va=0x140d05d50 size=95 symbol=SetLocalAnglesConvertA_140D05D50 status=cleaned name=sub_140d05d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalAnglesConvertA_140D05D50(OriginEnt* self, const Vector* in)
{
    Vector ang;
    ConvertVecA_Stub(in, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 1, 0, 1);
    else
        SetLocalAnglesSimple_140D02300(self, &ang);
}

// @decomp va=0x140d05db0 size=101 symbol=SetAbsAnglesConvertB_140D05DB0 status=cleaned name=sub_140d05db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsAnglesConvertB_140D05DB0(OriginEnt* self, const Vector* in, const void* extra)
{
    Vector ang;
    ConvertVecB_Stub(in, extra, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 0, 0, 1);
    else
        SetAbsAnglesSimple_140D018F0(self, &ang);
}

// @decomp va=0x140d05e20 size=101 symbol=SetLocalAnglesConvertB_140D05E20 status=cleaned name=sub_140d05e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalAnglesConvertB_140D05E20(OriginEnt* self, const Vector* in, const void* extra)
{
    Vector ang;
    ConvertVecB_Stub(in, extra, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 1, 0, 1);
    else
        SetLocalAnglesSimple_140D02300(self, &ang);
}

extern "C" __declspec(dllexport) void _keep_ltcg_angles(OriginEnt* oe, const Vector* v, const void* x)
{
    SetAbsAnglesConvertA_140D05CF0(oe, v);
    SetLocalAnglesConvertA_140D05D50(oe, v);
    SetAbsAnglesConvertB_140D05DB0(oe, v, x);
    SetLocalAnglesConvertB_140D05E20(oe, v, x);
}

} // namespace AgW2BWorldLtcg
} // namespace ag_u1

// --- Merged from sv_world_ops_ltcg_fpprecise_6.cpp ---
namespace ag_u2 {
// Server entity stat checks, door close finalization, helicopter events, entity lookup helpers,
// Squirrel entity bindings, trigger activation handlers, and save/restore block set cleanup.


namespace AgW6AWorldLtcg
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;          // +0x78
};

struct SQObject
{
    u32 _type;
    u32 pad;
    u32 v0;
    u32 v1;
};

struct SQVM_Shared
{
    u8 pad00[0x4428];
    void* m_pStack;         // +0x4428
    u8 pad4430[0x8];
    s32 m_nError;           // +0x4438
};

struct SQVM
{
    u8 pad00[0x58];
    u8* m_pArgs;            // +0x58
    SQVM_Shared* m_pShared; // +0x60
};

struct IMemAlloc
{
    virtual void* Alloc(u64 n) = 0;
    virtual void* Realloc(void* p, u64 n) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reserved3() = 0;
    virtual void* Reserved4() = 0;
    virtual void Free(void* p) = 0;
};

struct CUtlMemory
{
    void* m_pMemory;        // +0x00
    u64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern u8* g_pPlayerTable_165E4B850;
    extern u32 g_PlayerFloatOff_142386EB8;
    extern Vector g_Vec3Fallback_167215060;
    extern u8 g_ScriptTypeTag_1423A29D0;
    extern u8 g_SoundscapeHashA_142895798[];
    extern u8 g_SoundscapeHashB_14289D2F0[];
    extern u8 g_PathTableB_142899510[];
    extern u8 g_HeliTableB_1428986B8[];
    extern IMemAlloc* g_pMemAlloc_14D40B538;

    void Warning_1408DDB70(const char* fmt, ...);
    void GetEntityCenter_140E457B0(Vector* outVec, u8* ent, const Vector* mins, const Vector* maxs);
    void ResetState_140D649B0(u8* self);
    void DoorThinkLoop_140C321B0(u8* self);
    void EntSetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
    void UpdateAbsOrigin_140D00790(u8* self);
    void PushBool_141061CD0(SQVM* v, bool val);
    void PushEnt_140B38440(SQVM* v, CBaseEntity* ent);
    void ThrowError_141055B50(void* stack, SQVM* v);
    bool SqGetEntity_1410586E0(SQVM* v, CBaseEntity** outEnt);
    void CallD650C0_140D650C0(CBaseEntity* ent, CBaseEntity* other, s32 zero);
    void CallD0A340_140D0A340(CBaseEntity* ent, CBaseEntity* other);
    bool CallD64EA0_140D64EA0(CBaseEntity* ent, CBaseEntity* other);
    const char* GetKeyStr_140C947A0(u8* arg);
    void HeliSetTarget_140CB1490(u8* self, u8* target);
    u8* HashLookup_14119FA5C(u8* key, s32 a2, u8* tableA, u8* tableB, s32 a5);
    IMemAlloc* CreateGlobalMemAlloc_140462930();
}

static __forceinline void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline void PurgeMem(CUtlMemory* mem)
{
    if (mem->m_nGrowSize >= 0)
    {
        if (mem->m_pMemory)
        {
            IMemAlloc* a = g_pMemAlloc_14D40B538;
            if (!a)
            {
                a = CreateGlobalMemAlloc_140462930();
                g_pMemAlloc_14D40B538 = a;
            }
            a->Free(mem->m_pMemory);
            mem->m_pMemory = nullptr;
        }
        mem->m_nAllocationCount = 0;
    }
}

// @decomp va=0x140e45d30 symbol=Script_GetEntCenter_140E45D30 status=cleaned name=sub_140e45d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* Script_GetEntCenter_140E45D30(Vector* outVec, u8* ent, const Vector* mins, const Vector* maxs)
{
    if (!ent)
    {
        Warning_1408DDB70("Given ent cannot be null.");
        *outVec = g_Vec3Fallback_167215060;
        return outVec;
    }
    Vector tmp;
    GetEntityCenter_140E457B0(&tmp, ent, mins, maxs);
    *outVec = tmp;
    return outVec;
}

// @decomp va=0x140c68030 symbol=Entity_HasPositiveStat_140C68030 status=cleaned name=sub_140c68030 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_HasPositiveStat_140C68030(u8* self)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self))
    {
        u8* p = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self) ? self : nullptr;
        u8* base = *reinterpret_cast<u8**>(p + 0x5f08);
        return *reinterpret_cast<float*>(base + g_PlayerFloatOff_142386EB8) > 0.0f;
    }
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x230))(self))
    {
        u8* p = (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x230))(self) ? self : nullptr;
        s64 slot = *reinterpret_cast<s32*>(p + 0x5b40);
        return *reinterpret_cast<float*>(g_pPlayerTable_165E4B850 + slot * 0x1e10 + 0x1b78) > 0.0f;
    }
    return false;
}

// @decomp va=0x140c32590 symbol=Door_FinishClose_140C32590 status=cleaned name=sub_140c32590 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Door_FinishClose_140C32590(u8* self)
{
    u32 fx = *reinterpret_cast<u32*>(self + 0xc8);
    if (fx & 0x20u)
    {
        u32 nextFx = fx & ~0x20u;
        if (fx != nextFx)
        {
            MarkEdictChanged(self);
            *reinterpret_cast<u32*>(self + 0xc8) = nextFx;
        }
    }
    s16 idx = *reinterpret_cast<s16*>(self + 0x58);
    u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
    _InterlockedAnd16(reinterpret_cast<short*>(pFlags), static_cast<short>(0xffbf));
    ResetState_140D649B0(self);
    if ((*reinterpret_cast<float*>(self + 0xb18) != 0.0f && *reinterpret_cast<float*>(self + 0xb48) > 1.0f) ||
        (*reinterpret_cast<u32*>(self + 0x5b4) & 2) != 0)
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = DoorThinkLoop_140C321B0;
        EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime, nullptr);
        *reinterpret_cast<float*>(self + 0xb44) = gpGlobals_14D4EC368->m_flCurTime;
    }
    if (*reinterpret_cast<float*>(self + 0xb1c) != 0.0f)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<float*>(self + 0xb1c) = 0.0f;
    }
}

// @decomp va=0x140d2f030 symbol=CBaseHelicopter_OnEvent_140D2F030 status=cleaned name=CBaseHelicopter::vfunc_487 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_OnEvent_140D2F030(u8* self, u8* eventData)
{
    if (eventData[0x354] == 1)
    {
        *reinterpret_cast<u64*>(self + 0x490) = 0;
        EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime, nullptr);
    }
}

// @decomp va=0x140c11bf0 symbol=CSaveRestoreBlockSet_PreSave_140C11BF0 status=cleaned name=CSaveRestoreBlockSet::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_PreSave_140C11BF0(u8* self)
{
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x40); ++i)
    {
        u8* handler = (*reinterpret_cast<u8***>(self + 0x28))[i];
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(handler) + 0x20))(handler);
    }
    *reinterpret_cast<s32*>(self + 0x68) = 0;
    PurgeMem(reinterpret_cast<CUtlMemory*>(self + 0x50));
}

// @decomp va=0x140c12000 symbol=CSaveRestoreBlockSet_PostRestore_140C12000 status=cleaned name=CSaveRestoreBlockSet::vfunc_8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_PostRestore_140C12000(u8* self)
{
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x40); ++i)
    {
        u8* handler = (*reinterpret_cast<u8***>(self + 0x28))[i];
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(handler) + 0x40))(handler);
    }
    *reinterpret_cast<s32*>(self + 0x68) = 0;
    PurgeMem(reinterpret_cast<CUtlMemory*>(self + 0x50));
}

namespace IpraCallers
{
static volatile u64 g_ipraSink;
static volatile u64 g_ipraClobber;
static volatile u64 g_ipraClobber2;

// Real callee keeps its argument registers live across the call.
static DECOMP_NOINLINE CBaseEntity* ScriptGetEntity_141056980(SQVM* v, SQObject* obj, void* typeTag)
{
    u64 a = reinterpret_cast<u64>(v);
    u64 b = reinterpret_cast<u64>(obj);
    u64 c = reinterpret_cast<u64>(typeTag);
    u64 d = g_ipraClobber;
    u64 e = g_ipraClobber2;
    g_ipraSink = (a ^ d) + (b ^ e) + c;
    return reinterpret_cast<CBaseEntity*>(g_ipraSink);
}

// Real callee had its unused `this` (rcx) eliminated by link-time codegen.
static DECOMP_NOINLINE CBaseEntity* FindNearest_140D375E0(void*, CBaseEntity* ent, void* name, void* pos, float radius)
{
    u64 h = reinterpret_cast<u64>(ent) ^ reinterpret_cast<u64>(name) ^ reinterpret_cast<u64>(pos) ^ static_cast<u64>(radius);
    g_ipraSink = h + g_ipraClobber;
    return reinterpret_cast<CBaseEntity*>(g_ipraSink);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_FindNearest_140D375E0(void* u, CBaseEntity* ent, void* name, void* pos, float r)
{
    return FindNearest_140D375E0(u, ent, name, pos, r);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_ScriptGetEntity_Ipra_141056980(SQVM* v, SQObject* obj, void* tag)
{
    return ScriptGetEntity_141056980(v, obj, tag);
}

// @decomp va=0x140e647c0 symbol=SQ_FindNearestEntity_140E647C0 status=cleaned name=sub_140e647c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_FindNearestEntity_140E647C0(SQVM* v)
{
    u8* args = v->m_pArgs;
    float radius = (*reinterpret_cast<u32*>(args + 0x40) == 0x5000004u)
        ? *reinterpret_cast<float*>(args + 0x48)
        : static_cast<float>(*reinterpret_cast<s32*>(args + 0x48));
    void* nameArg = *reinterpret_cast<void**>(args + 0x28);
    SQObject obj[2];
    obj[1] = *reinterpret_cast<SQObject*>(args + 0x10);
    CBaseEntity* ent = ScriptGetEntity_141056980(v, &obj[1], &g_ScriptTypeTag_1423A29D0);
    CBaseEntity* res = FindNearest_140D375E0(ent, ent, reinterpret_cast<u8*>(nameArg) + 0x40, args + 0x34, radius);
    PushEnt_140B38440(v, res);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 1;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}
} // namespace IpraCallers

namespace DeadThisCallers
{
extern "C"
{
    CBaseEntity* __ext_FindEntityByName_140D37240(u8* start, const char* name, u8* a4, u8* a5, u8* a6);
    CBaseEntity* __ext_ScriptGetEntity_141056980(SQObject* obj, void* typeTag);
}

// Dead `this` (rcx): forward live args so callers match volatile register clobbering without extra `mov rcx, ...`.
static DECOMP_NOINLINE CBaseEntity* ScriptGetEntity_141056980(SQVM*, SQObject* obj, void* typeTag)
{
    return __ext_ScriptGetEntity_141056980(obj, typeTag);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_ScriptGetEntity_141056980(SQVM* v, SQObject* obj, void* tag)
{
    return ScriptGetEntity_141056980(v, obj, tag);
}

// Dead `this` (rcx) + dead 7th arg: preserves 0x40/0x48 frame allocation without writing [rsp+0x30].
static DECOMP_NOINLINE CBaseEntity* FindEntityByName_140D37240(void*, u8* start, const char* name, u8* a4, u8* a5, u8* a6, s32 dead7)
{
    (void)dead7;
    return __ext_FindEntityByName_140D37240(start, name, a4, a5, a6);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_FindEntityByName_140D37240(void* u, u8* s, const char* n, u8* a4, u8* a5, u8* a6, s32 d7)
{
    return FindEntityByName_140D37240(u, s, n, a4, a5, a6, d7);
}

static __forceinline void SetHandle(u32* slot, CBaseEntity* other)
{
    *slot = other ? other->m_hEnt : 0xffffffffu;
}

// @decomp va=0x140d18e30 symbol=SQ_CallD650C0_140D18E30 status=cleaned name=sub_140d18e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CallD650C0_140D18E30(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    SQObject obj;
    obj = *reinterpret_cast<SQObject*>(v->m_pArgs + 0x10);
    CBaseEntity* other = ScriptGetEntity_141056980(v, &obj, &g_ScriptTypeTag_1423A29D0);
    if (other)
        CallD650C0_140D650C0(ent, other, 0);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 0;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140d143d0 symbol=SQ_UnlinkFromEnt_140D143D0 status=cleaned name=sub_140d143d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_UnlinkFromEnt_140D143D0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    SQObject obj;
    obj = *reinterpret_cast<SQObject*>(v->m_pArgs + 0x10);
    CBaseEntity* other = ScriptGetEntity_141056980(v, &obj, &g_ScriptTypeTag_1423A29D0);
    if (!other)
        Warning_1408DDB70("UnlinkFromEnt: Argument given is not an entity\n");
    else
        CallD0A340_140D0A340(ent, other);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 0;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140d18da0 symbol=SQ_CallD64EA0_140D18DA0 status=cleaned name=sub_140d18da0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CallD64EA0_140D18DA0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    SQObject obj;
    obj = *reinterpret_cast<SQObject*>(v->m_pArgs + 0x10);
    CBaseEntity* other = ScriptGetEntity_141056980(v, &obj, &g_ScriptTypeTag_1423A29D0);
    if (other)
        PushBool_141061CD0(v, CallD64EA0_140D64EA0(ent, other));
    else
        PushBool_141061CD0(v, false);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 1;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140e738c0 symbol=SQ_SetEntHandle6D80_140E738C0 status=cleaned name=sub_140e738c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetEntHandle6D80_140E738C0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    SQObject obj;
    obj = *reinterpret_cast<SQObject*>(v->m_pArgs + 0x10);
    CBaseEntity* other = ScriptGetEntity_141056980(v, &obj, &g_ScriptTypeTag_1423A29D0);
    SetHandle(reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x6d80), other);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 0;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140e29b40 symbol=CTriggerLook_Activate_140E29B40 status=cleaned name=CTriggerLook::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerLook_Activate_140E29B40(u8* self)
{
    const char* name = *reinterpret_cast<const char**>(self + 0xd0);
    if (!name)
        name = "";
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, 0);
    *reinterpret_cast<u32*>(self + 0xd10) = ent ? ent->m_hEnt : 0xffffffffu;
}

// @decomp va=0x140e2fad0 symbol=CTriggerProximity_Activate_140E2FAD0 status=cleaned name=CTriggerProximity::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerProximity_Activate_140E2FAD0(u8* self)
{
    const char* name = *reinterpret_cast<const char**>(self + 0xce8);
    if (!name)
        name = "";
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, 0);
    *reinterpret_cast<u32*>(self + 0xce0) = ent ? ent->m_hEnt : 0xffffffffu;
}

// @decomp va=0x140e38eb0 symbol=Entity_FindAndNotify_140E38EB0 status=cleaned name=sub_140e38eb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_FindAndNotify_140E38EB0(const char* name, u8* arg)
{
    if (name)
    {
        CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, arg, nullptr, 0);
        if (ent)
        {
            u32 flags = reinterpret_cast<u32 (*)(CBaseEntity*)>(ent->vftable[0x100 / 8])(ent);
            if (flags & (1u << 28))
                return reinterpret_cast<bool (*)(CBaseEntity*, u8*)>(ent->vftable[0x228 / 8])(ent, arg);
        }
    }
    return true;
}

// @decomp va=0x140e096c0 symbol=CTriggerSoundscape_Activate_140E096C0 status=cleaned name=CTriggerSoundscape::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerSoundscape_Activate_140E096C0(u8* self)
{
    const char* name = *reinterpret_cast<const char**>(self + 0xce8);
    if (!name)
        name = "";
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, 0);
    u8* entry = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_SoundscapeHashB_14289D2F0, 0);
    if (entry)
        *reinterpret_cast<s32*>(self + 0xce0) = *reinterpret_cast<s32*>(entry + 8);
    else
        *reinterpret_cast<s32*>(self + 0xce0) = -1;
}

// @decomp va=0x140e2b330 symbol=Trigger_PropagateTarget_140E2B330 status=cleaned name=sub_140e2b330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Trigger_PropagateTarget_140E2B330(u8* self, u8** args)
{
    CBaseEntity* ent = nullptr;
    for (;;)
    {
        u8* a4 = args[0];
        u8* a5 = args[1];
        const char* name = *reinterpret_cast<const char**>(self + 0xd0);
        if (!name)
            name = "";
        ent = FindEntityByName_140D37240(nullptr, reinterpret_cast<u8*>(ent), name, nullptr, a4, a5, 0);
        if (!ent)
            break;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(ent) + 0xd0) = *reinterpret_cast<u64*>(self + 0xb10);
        if (reinterpret_cast<bool (*)(CBaseEntity*)>(ent->vftable[0x230 / 8])(ent))
            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x5c50) = 0xffffffffu;
    }
}

// @decomp va=0x140d74970 symbol=CPathCorner_Spawn_140D74970 status=cleaned name=CPathCorner::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPathCorner_Spawn_140D74970(u8* self)
{
    const char* name = *reinterpret_cast<const char**>(self + 0xd0);
    CBaseEntity* ent;
    if (!name)
        ent = nullptr;
    else
        ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, 0);
    u8* next = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_PathTableB_142899510, 0);
    *reinterpret_cast<u8**>(self + 0xb30) = next;
    if (next)
        *reinterpret_cast<u8**>(next + 0xb28) = self;
    *reinterpret_cast<u32*>(self + 0xb24) = 0xffffffffu;
}

// @decomp va=0x140cb1ea0 symbol=CBaseHelicopter_InputSetTarget_140CB1EA0 status=cleaned name=CBaseHelicopter::vfunc_480 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_InputSetTarget_140CB1EA0(u8* self, u8* input)
{
    const char* name = GetKeyStr_140C947A0(input + 0x10);
    if (!name || name[0] == '\0')
        name = nullptr;
    *reinterpret_cast<u32*>(self + 0x66fc) = 0;
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name ? name : "", nullptr, nullptr, nullptr, 0);
    if (ent)
    {
        u8* target = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_HeliTableB_1428986B8, 0);
        if (target)
            HeliSetTarget_140CB1490(self, target);
    }
    *reinterpret_cast<u32*>(self + 0x6728) = 0;
}

// @decomp va=0x140d70270 symbol=CNPC_Dropship_InputSetTarget_140D70270 status=cleaned name=CNPC_Dropship::vfunc_480 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Dropship_InputSetTarget_140D70270(u8* self, u8* input)
{
    if (static_cast<u32>(*reinterpret_cast<s32*>(self + 0x6a80) - 9) <= 2u)
    {
        *reinterpret_cast<u32*>(self + 0x6a80) = 0;
        *reinterpret_cast<u32*>(self + 0x6a90) = 0xffffffffu;
    }
    const char* name = GetKeyStr_140C947A0(input + 0x10);
    if (!name || name[0] == '\0')
        name = nullptr;
    *reinterpret_cast<u32*>(self + 0x66fc) = 0;
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name ? name : "", nullptr, nullptr, nullptr, 0);
    if (ent)
    {
        u8* target = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_HeliTableB_1428986B8, 0);
        if (target)
            HeliSetTarget_140CB1490(self, target);
    }
    *reinterpret_cast<u32*>(self + 0x6728) = 0;
}

// @decomp va=0x140d375e0 symbol=FindEntityByNameWithin_140D375E0 status=cleaned name=sub_140d375e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* FindEntityByNameWithin_140D375E0(void*, u8* start, const char* name, const Vector* origin, float radius)
{
    float radSq = radius * radius;
    if (radSq == 0.0f)
        return FindEntityByName_140D37240(nullptr, start, name, nullptr, nullptr, nullptr, 0);
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, start, name, nullptr, nullptr, nullptr, 0);
    while (ent)
    {
        if (static_cast<s16>(ent->m_edict) != -1)
        {
            u8* e = reinterpret_cast<u8*>(ent);
            if (u8(*reinterpret_cast<u32*>(e + 0x230) >> 11) & 1)
                UpdateAbsOrigin_140D00790(e);
            float dx = *reinterpret_cast<float*>(e + 0x450) - origin->x;
            float dy = *reinterpret_cast<float*>(e + 0x454) - origin->y;
            float dz = *reinterpret_cast<float*>(e + 0x458) - origin->z;
            if (dy * dy + dx * dx + dz * dz < radSq)
                return ent;
        }
        ent = FindEntityByName_140D37240(nullptr, reinterpret_cast<u8*>(ent), name, nullptr, nullptr, nullptr, 0);
    }
    return nullptr;
}

static FORCEINLINE CBaseEntity* FindByNameNearest(const char* name, const Vector* origin, float maxDist)
{
    float bestDistSq = maxDist * maxDist;
    CBaseEntity* best = nullptr;
    if (bestDistSq == 0.0f)
        bestDistSq = 3.0f * 131072.0f * 131072.0f;
    CBaseEntity* ent = FindEntityByName_140D37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, 0);
    while (ent)
    {
        if (static_cast<s16>(ent->m_edict) != -1)
        {
            u8* e = reinterpret_cast<u8*>(ent);
            if (u8(*reinterpret_cast<u32*>(e + 0x230) >> 11) & 1)
                UpdateAbsOrigin_140D00790(e);
            float dx = *reinterpret_cast<float*>(e + 0x450) - origin->x;
            float dy = *reinterpret_cast<float*>(e + 0x454) - origin->y;
            float dz = *reinterpret_cast<float*>(e + 0x458) - origin->z;
            float dSq = dy * dy + dx * dx + dz * dz;
            if (dSq < bestDistSq)
            {
                best = ent;
                bestDistSq = dSq;
            }
        }
        ent = FindEntityByName_140D37240(nullptr, reinterpret_cast<u8*>(ent), name, nullptr, nullptr, nullptr, 0);
    }
    return best;
}

// @decomp va=0x140d374d0 symbol=FindEntityByNameNearest_140D374D0 status=cleaned name=sub_140d374d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* FindEntityByNameNearest_140D374D0(void*, const char* name, const Vector* origin, float maxDist)
{
    return FindByNameNearest(name, origin, maxDist);
}

static DECOMP_NOINLINE CBaseEntity* ScriptFindByNameNearest_140D374D0(void*, const char* name, const Vector* origin, float maxDist,
    CBaseEntity* = nullptr, CBaseEntity* = nullptr, CBaseEntity* = nullptr)
{
    return FindByNameNearest(name, origin, maxDist);
}

// @decomp va=0x140e64860 size=118 symbol=SQ_FindEntityByNameNearest status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_FindEntityByNameNearest(SQVM* v)
{
    u8* args = v->m_pArgs;
    float radius = (*reinterpret_cast<u32*>(args + 0x30) == 0x5000004u)
        ? *reinterpret_cast<float*>(args + 0x38)
        : static_cast<float>(*reinterpret_cast<s32*>(args + 0x38));
    const char* name = *reinterpret_cast<const char**>(args + 0x18);
    const Vector* origin = reinterpret_cast<const Vector*>(args + 0x24);
    CBaseEntity* entity = ScriptFindByNameNearest_140D374D0(nullptr, name + 0x40, origin, radius);
    PushEnt_140B38440(v, entity);
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return 1;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

extern "C"
{
    CBaseEntity* __ext_FindByClass_140D37170(CBaseEntity* start, const char* name);
    s32 __ext_CallC60B70_140C60B70(SQVM* v, s32 clientIdx);
    s32 __ext_CallC60E80_140C60E80(SQVM* v, s32 clientIdx);
    u8* __ext_CallBD6950_140BD6950(CBaseEntity* ent, const char* name);
}

// Dead `this` / unused middle parameters eliminated by link-time codegen.
static DECOMP_NOINLINE CBaseEntity* FindByClass_140D37170(void*, CBaseEntity* start, const char* name)
{
    return __ext_FindByClass_140D37170(start, name);
}
static DECOMP_NOINLINE s32 CallC60B70_140C60B70(SQVM* v, void*, void*, s32 clientIdx)
{
    return __ext_CallC60B70_140C60B70(v, clientIdx);
}
static DECOMP_NOINLINE s32 CallC60E80_140C60E80(SQVM* v, void*, void*, s32 clientIdx)
{
    return __ext_CallC60E80_140C60E80(v, clientIdx);
}
static DECOMP_NOINLINE u8* CallBD6950_140BD6950(void*, CBaseEntity* ent, const char* name)
{
    return __ext_CallBD6950_140BD6950(ent, name);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE CBaseEntity* __keep_FindByClass_140D37170(void* u, CBaseEntity* s, const char* n)
{
    return FindByClass_140D37170(u, s, n);
}
extern "C" __declspec(dllexport) DECOMP_NOINLINE s32 __keep_CallC60B70_140C60B70(SQVM* v, void* a, void* b, s32 c)
{
    return CallC60B70_140C60B70(v, a, b, c);
}
extern "C" __declspec(dllexport) DECOMP_NOINLINE s32 __keep_CallC60E80_140C60E80(SQVM* v, void* a, void* b, s32 c)
{
    return CallC60E80_140C60E80(v, a, b, c);
}
extern "C" __declspec(dllexport) DECOMP_NOINLINE u8* __keep_CallBD6950_140BD6950(void* a, CBaseEntity* b, const char* c)
{
    return CallBD6950_140BD6950(a, b, c);
}

static __forceinline s32 CheckVMReturn(SQVM* v, s32 nRet)
{
    SQVM_Shared* shared = v->m_pShared;
    if (shared->m_nError == 0)
        return nRet;
    ThrowError_141055B50(shared->m_pStack, v);
    return -1;
}

// @decomp va=0x140de9a90 symbol=PointCamera_SetActiveA_140DE9A90 status=cleaned name=sub_140de9a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PointCamera_SetActiveA_140DE9A90(u8* self)
{
    CBaseEntity* cam = FindByClass_140D37170(nullptr, nullptr, "point_camera");
    while (cam)
    {
        u8* c = reinterpret_cast<u8*>(cam);
        c[0xb1e] = 0;
        if (c[0xb1d] != 0)
        {
            MarkEdictChanged(c);
            c[0xb1d] = 0;
        }
        cam = FindByClass_140D37170(nullptr, cam, "point_camera");
    }
    self[0xb1e] = 1;
}

// @decomp va=0x140de9b80 size=170 symbol=PointCamera_SetActiveB_140DE9B80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PointCamera_SetActiveB_140DE9B80(u8* self)
{
    CBaseEntity* cam = FindByClass_140D37170(nullptr, nullptr, "point_camera");
    while (cam)
    {
        u8* c = reinterpret_cast<u8*>(cam);
        if (c[0xb1d] != 0)
        {
            MarkEdictChanged(c);
            c[0xb1d] = 0;
        }
        cam = FindByClass_140D37170(nullptr, cam, "point_camera");
    }
    self[0xb1e] = 1;
    _ReadWriteBarrier();
    if (self[0xb1d] != 1)
    {
        MarkEdictChanged(self);
        self[0xb1d] = 1;
    }
}

// @decomp va=0x140d376f0 symbol=FindEntityByClassnameNearest_140D376F0 status=cleaned name=sub_140d376f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* FindEntityByClassnameNearest_140D376F0(void*, const char* name, const Vector* origin, float maxDist)
{
    float bestDistSq = maxDist * maxDist;
    CBaseEntity* best = nullptr;
    if (bestDistSq == 0.0f)
        bestDistSq = 3.0f * 131072.0f * 131072.0f;
    CBaseEntity* ent = FindByClass_140D37170(nullptr, nullptr, name);
    while (ent)
    {
        if (static_cast<s16>(ent->m_edict) != -1)
        {
            u8* e = reinterpret_cast<u8*>(ent);
            if (u8(*reinterpret_cast<u32*>(e + 0x230) >> 11) & 1)
                UpdateAbsOrigin_140D00790(e);
            float dx = *reinterpret_cast<float*>(e + 0x450) - origin->x;
            float dy = *reinterpret_cast<float*>(e + 0x454) - origin->y;
            float dz = *reinterpret_cast<float*>(e + 0x458) - origin->z;
            float dSq = dy * dy + dx * dx + dz * dz;
            if (dSq < bestDistSq)
            {
                best = ent;
                bestDistSq = dSq;
            }
        }
        ent = FindByClass_140D37170(nullptr, ent, name);
    }
    return best;
}

// @decomp va=0x140e5c8d0 symbol=SQ_ClientActionA_140E5C8D0 status=cleaned name=sub_140e5c8d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ClientActionA_140E5C8D0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    s32 ret = CallC60B70_140C60B70(v, nullptr, nullptr, ent->m_edict - 1);
    return CheckVMReturn(v, ret);
}

// @decomp va=0x140e5c980 symbol=SQ_ClientActionB_140E5C980 status=cleaned name=sub_140e5c980 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ClientActionB_140E5C980(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    s32 ret = CallC60E80_140C60E80(v, nullptr, nullptr, ent->m_edict - 1);
    return CheckVMReturn(v, ret);
}

// @decomp va=0x140e778d0 symbol=SQ_FindChildByName_140E778D0 status=cleaned name=sub_140e778d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_FindChildByName_140E778D0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    u8* strObj = *reinterpret_cast<u8**>(v->m_pArgs + 0x18);
    u8* child = CallBD6950_140BD6950(nullptr, ent, reinterpret_cast<const char*>(strObj + 0x40));
    PushEnt_140B38440(v, reinterpret_cast<CBaseEntity*>(child));
    return CheckVMReturn(v, 1);
}

// @decomp va=0x140c8d2c0 symbol=SQ_SetFloat1244_140C8D2C0 status=cleaned name=sub_140c8d2c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetFloat1244_140C8D2C0(SQVM* v)
{
    CBaseEntity* ent;
    if (!SqGetEntity_1410586E0(v, &ent))
        return -1;
    u8* args = v->m_pArgs;
    float val = (*reinterpret_cast<u32*>(args + 0x10) == 0x5000004u)
        ? *reinterpret_cast<float*>(args + 0x18)
        : static_cast<float>(*reinterpret_cast<s32*>(args + 0x18));
    u8* e = reinterpret_cast<u8*>(ent);
    *reinterpret_cast<float*>(e + 0x1244) = val;
    *reinterpret_cast<u32*>(e + 0x1240) = *reinterpret_cast<u32*>(&gpGlobals_14D4EC368->m_flCurTime);
    return CheckVMReturn(v, 0);
}
} // namespace DeadThisCallers

} // namespace AgW6AWorldLtcg
} // namespace ag_u2

// --- Merged from sv_world_ops_ltcg_fpprecise_7.cpp ---
namespace ag_u3 {
// Server entity creation, precache, light/script post-init, vehicle spawn, and think update helpers.


namespace AgW6BWorldLtcg
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
};

struct CEntInfo48
{
    CBaseEntity* m_pEntity; // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;      // +0x10
    u8 pad14[0x30];
    float m_flFrameTime;    // +0x44
    u8 pad48[0x28];
    s32 m_nMaxEntities;     // +0x70
    u8 pad74[0x04];
    u8* m_pEdicts;          // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern void* g_pEngineServer_14D4EC388;
    extern CEntInfo48 g_EntList_14241F1A8[];
    extern s16 g_CreateEntIdx_141725748;
    extern u16 g_CreateEntFlag_14172A654;
    extern u8 g_SoundscapeHashA_142895798[];
    extern u8 g_WaypointTableB_1428970D8[];
    extern u8 g_TaskListTableB_142896CE8[];
    extern u8* g_pCSMCVar_14241D438;
    extern void* g_pCSMLightObj_14D4ECBD0;
    extern u8 g_PrecacheTable_1427AA4A8[];
    extern CBaseEntity* g_pScriptNetDataGlobal_1695075E8;
    extern void* g_pScriptVM_14D4EA680;

    void* GetEntFactoryDict_140E36520();
    void __ext_DispatchSpawn_140D37B30(CBaseEntity* ent);
    void __ext_CallE5BD80_140E5BD80(CBaseEntity** pSelf);
    u8* HashLookup_14119FA5C(u8* key, s32 a2, u8* tableA, u8* tableB, s32 a5);
    void EntActivate_140E39180(u8* ent);
    void CallCCCE10_140CCCE10(CBaseEntity* ent);
    void CallFFB010_140FFB010(void* obj, void* arg);
    void CallE37170_140E37170(CBaseEntity* ent);
    void Call480190_140480190(u8* tbl, u16* outIdx, const char* name);
    void Call480280_140480280(u8* tbl, u16* outIdx, const char* name);
    void CallC181B0_140C181B0(CBaseEntity* ent, s32 a, s32 b);
    void CallScriptCallback_1410559F0(void* vm, const char* name);
    void SetAbsOrigin_140D01340(CBaseEntity* ent, const Vector* pos);
    void SetAbsAngles_140D018F0(CBaseEntity* ent, const Vector* ang);
    void SetModel_140B61AB0(CBaseEntity* ent, const char* model);
    void PrecacheModel_140CFDCC0(const char* name);
    void CallB72690_140B72690(u8* coll, s32 mode);
    void CallCCCCA0_140CCCCA0(CBaseEntity* ent);
    s32 CallCC53A0_140CC53A0(CBaseEntity* ent, s32 arg);
    void CallB4E7C0_140B4E7C0(CBaseEntity* ent, s32 idx);
    void EntSetNextThink_140B5CEC0(CBaseEntity* ent, float time, const char* ctx);
    void CallDED3E0_140DED3E0(CBaseEntity* ent);
    void CallD899D0_140D899D0(CBaseEntity* ent);
}

static DECOMP_NOINLINE void DispatchSpawn_140D37B30(void*, CBaseEntity* ent)
{
    __ext_DispatchSpawn_140D37B30(ent);
}

static DECOMP_NOINLINE void CallE5BD80_140E5BD80(void*, CBaseEntity** pSelf)
{
    __ext_CallE5BD80_140E5BD80(pSelf);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_DispatchSpawn_140D37B30(void* u, CBaseEntity* e)
{
    DispatchSpawn_140D37B30(u, e);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_CallE5BD80_140E5BD80(void* u, CBaseEntity** p)
{
    CallE5BD80_140E5BD80(u, p);
}

static __forceinline CBaseEntity* ResolveHandle(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_SerialNumber == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

static __forceinline void MarkEdictChanged(CBaseEntity* ent)
{
    s16 idx = ent->m_edict;
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
}

static __forceinline CBaseEntity* CreateEntByName(const char* name)
{
    void* dict = GetEntFactoryDict_140E36520();
    u8* net = reinterpret_cast<u8* (*)(void*, const char*)>((*reinterpret_cast<void***>(dict))[1])(dict, name);
    g_CreateEntIdx_141725748 = -1;
    return net ? *reinterpret_cast<CBaseEntity**>(net + 8) : nullptr;
}

static __forceinline CBaseEntity* CreateAndSpawnEnt(const char* name)
{
    void* dict = GetEntFactoryDict_140E36520();
    u8* net = reinterpret_cast<u8* (*)(void*, const char*)>((*reinterpret_cast<void***>(dict))[1])(dict, name);
    g_CreateEntIdx_141725748 = -1;
    if (!net)
        return nullptr;
    CBaseEntity* ent = *reinterpret_cast<CBaseEntity**>(net + 8);
    DispatchSpawn_140D37B30(nullptr, ent);
    return ent;
}

// @decomp va=0x140c7c900 symbol=CreatePlayerWaypoint_140C7C900 status=cleaned name=sub_140c7c900 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CreatePlayerWaypoint_140C7C900()
{
    CBaseEntity* ent = CreateAndSpawnEnt("player_waypoint");
    return HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_WaypointTableB_1428970D8, 0);
}

// @decomp va=0x140db63a0 symbol=CreateEntWithFlag_140DB63A0 status=cleaned name=sub_140db63a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateEntWithFlag_140DB63A0(const char* name, u16 flag)
{
    g_CreateEntFlag_14172A654 = flag;
    CBaseEntity* ent = CreateAndSpawnEnt(name);
    void* eng = g_pEngineServer_14D4EC388;
    if (reinterpret_cast<bool (*)(void*, s32)>((*reinterpret_cast<void***>(eng))[0x1f0 / 8])(eng, ent->m_edict - 1))
        CallCCCE10_140CCCE10(ent);
    return ent;
}

// @decomp va=0x140c06aa0 symbol=CreatePlayerTaskList_140C06AA0 status=cleaned name=sub_140c06aa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CreatePlayerTaskList_140C06AA0()
{
    CBaseEntity* ent = CreateAndSpawnEnt("player_tasklist");
    u8* obj = HashLookup_14119FA5C(reinterpret_cast<u8*>(ent), 0, g_SoundscapeHashA_142895798, g_TaskListTableB_142896CE8, 0);
    EntActivate_140E39180(obj);
    return obj;
}

// @decomp va=0x140d468f0 symbol=CCSMLightManager_Init_140D468F0 status=cleaned name=CCSMLightManager::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CCSMLightManager_Init_140D468F0(void*)
{
    if (*reinterpret_cast<s32*>(g_pCSMCVar_14241D438 + 0x6c) == 0 || g_pCSMLightObj_14D4ECBD0 != nullptr)
        return;
    CBaseEntity* ent = CreateAndSpawnEnt("env_cascade_light");
    if (ent)
    {
        reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
        EntActivate_140E39180(reinterpret_cast<u8*>(ent));
    }
}

// @decomp va=0x140e390f0 symbol=PrecacheWeaponX_140E390F0 status=cleaned name=sub_140e390f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PrecacheWeaponX_140E390F0(void* arg)
{
    CBaseEntity* ent = CreateAndSpawnEnt("weaponx");
    if (!ent)
        return false;
    void* obj = reinterpret_cast<void* (*)(CBaseEntity*)>(ent->vftable[0x250 / 8])(ent);
    CallFFB010_140FFB010(obj, arg);
    reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
    CallE37170_140E37170(ent);
    return true;
}

// @decomp va=0x140e39050 symbol=PrecacheEntityClass_140E39050 status=cleaned name=sub_140e39050 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PrecacheEntityClass_140E39050(const char* name)
{
    u16 idx;
    Call480190_140480190(g_PrecacheTable_1427AA4A8, &idx, name);
    if (idx != 0xffffu)
        return true;
    Call480280_140480280(g_PrecacheTable_1427AA4A8, &idx, name);
    CBaseEntity* ent = CreateAndSpawnEnt(name);
    if (!ent)
        return false;
    reinterpret_cast<void (*)(CBaseEntity*)>(ent->vftable[0xc0 / 8])(ent);
    CallE37170_140E37170(ent);
    return true;
}

// @decomp va=0x140e51960 symbol=CVScriptServerGameSystem_PostInit_140E51960 status=cleaned name=CVScriptServerGameSystem::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVScriptServerGameSystem_PostInit_140E51960(u8* self)
{
    if (gpGlobals_14D4EC368->m_nMaxEntities != 1)
    {
        CBaseEntity* ent = CreateAndSpawnEnt("script_net_data_global");
        g_pScriptNetDataGlobal_1695075E8 = ent;
        CallC181B0_140C181B0(ent, 0, 0);
    }
    if (g_pScriptVM_14D4EA680 && gpGlobals_14D4EC368->m_nMaxEntities != 1)
        CallScriptCallback_1410559F0(g_pScriptVM_14D4EA680, "CodeCallback_PostEntityInit");
    self[0x1c] = 1;
}

// @decomp va=0x140cf9780 symbol=CreateEntityAt_140CF9780 status=cleaned name=sub_140cf9780 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateEntityAt_140CF9780(const char* name, const Vector* origin, const Vector* angles, CBaseEntity* owner)
{
    CBaseEntity* ent = CreateEntByName(name);
    if (ent)
    {
        SetAbsOrigin_140D01340(ent, origin);
        SetAbsAngles_140D018F0(ent, angles);
        reinterpret_cast<void (*)(CBaseEntity*, CBaseEntity*)>(ent->vftable[0x98 / 8])(ent, owner);
        DispatchSpawn_140D37B30(nullptr, ent);
        return ent;
    }
    void* eng = g_pEngineServer_14D4EC388;
    reinterpret_cast<void (*)(void*)>((*reinterpret_cast<void***>(eng))[0xa8 / 8])(eng);
    return nullptr;
}

// @decomp va=0x140dec1a0 symbol=CPointSpotlight_ThinkUpdate_140DEC1A0 status=cleaned name=sub_140dec1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointSpotlight_ThinkUpdate_140DEC1A0(CBaseEntity* self)
{
    float next;
    if (ResolveHandle(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x310)))
        next = gpGlobals_14D4EC368->m_flFrameTime + gpGlobals_14D4EC368->m_flCurTime;
    else
        next = gpGlobals_14D4EC368->m_flCurTime + 0.1f;
    EntSetNextThink_140B5CEC0(self, next, nullptr);
    CallDED3E0_140DED3E0(self);
}

// @decomp va=0x140d89b10 symbol=CPhysicsNPCSolver_Spawn_140D89B10 status=cleaned name=CPhysicsNPCSolver::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysicsNPCSolver_Spawn_140D89B10(CBaseEntity* self)
{
    u8* e = reinterpret_cast<u8*>(self);
    if (e[0xb38])
    {
        CallD899D0_140D899D0(self);
    }
    else
    {
        CBaseEntity* target = ResolveHandle(*reinterpret_cast<u32*>(e + 0xb24));
        float* pTime = reinterpret_cast<float*>(reinterpret_cast<u8*>(target) + 0x3c0);
        if (*pTime < 3.4028234663852886e+38f)
            *pTime = 3.4028234663852886e+38f;
    }
    float next = *reinterpret_cast<float*>(e + 0xb30) + gpGlobals_14D4EC368->m_flCurTime;
    *reinterpret_cast<float*>(e + 0xb34) = next;
    EntSetNextThink_140B5CEC0(self, next, nullptr);
}

// @decomp va=0x140c46c90 symbol=CreateModelEntAt_140C46C90 status=cleaned name=sub_140c46c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE CBaseEntity* CreateModelEntAt_140C46C90(const char* className, const Vector* origin, const char* model, s32 seq)
{
    CBaseEntity* ent = CreateAndSpawnEnt(className);
    SetAbsOrigin_140D01340(ent, origin);
    SetModel_140B61AB0(ent, model);
    float* pScale = reinterpret_cast<float*>(reinterpret_cast<u8*>(ent) + 0xff4);
    if (*pScale != 1.0f)
    {
        MarkEdictChanged(ent);
        *pScale = 1.0f;
    }
    CallCCCCA0_140CCCCA0(ent);
    s32 idx = CallCC53A0_140CC53A0(ent, seq);
    if (idx != -1)
        CallB4E7C0_140B4E7C0(ent, idx);
    return ent;
}

// @decomp va=0x140e3cef0 symbol=CPlayerVehicle_Spawn_140E3CEF0 status=cleaned name=CPlayerVehicle::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_Spawn_140E3CEF0(CBaseEntity* self)
{
    const char* mdl = *reinterpret_cast<const char**>(reinterpret_cast<u8*>(self) + 0x68);
    if (!mdl)
        mdl = "";
    PrecacheModel_140CFDCC0(mdl);
    SetModel_140B61AB0(self, mdl);
    CallB72690_140B72690(reinterpret_cast<u8*>(self) + 0x328, 0xb);
    u8* pFlag = reinterpret_cast<u8*>(self) + 0x120d;
    if (*pFlag != 0)
    {
        MarkEdictChanged(self);
        *pFlag = 0;
    }
    CBaseEntity* tmp = self;
    CallE5BD80_140E5BD80(nullptr, &tmp);
}

} // namespace AgW6BWorldLtcg
} // namespace ag_u3
