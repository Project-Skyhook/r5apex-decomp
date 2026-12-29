// Shared weapon, NPC, projectile, and combat entity property accessors and helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <string.h>
#include <math.h>
#include <float.h>
#include <xmmintrin.h>

#define VTABLE_PAD_16_WEP(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct C_WeaponCopy48_WEP
{
    u32 f00, f04, f08, f0c;
    u32 f10, f14, f18, f1c;
    u32 f20, f24, f28, f2c;
    u32 f30, f34, f38, f3c;
    u8 b40;
    u8 b41;
    u8 pad_42[2];
    u32 f44;
};

struct C_NPCSub_WEP
{
    u8 pad_00[0x158];
    u32 flags;
};

struct C_NPC_WEP
{
    u8 pad_00[0x58];
    s16 m_nEdictIdx;            // +0x58
    u8 pad_5a[0x0e];
    const char* m_iszModel;     // +0x68
    u8 pad_70[0x5b88];
    u32 m_nCapabilities;        // +0x5bf8
    u8 pad_5bfc[0x2c];
    C_NPCSub_WEP* m_pSub;       // +0x5c28
    u8 pad_5c30[0xe60];
    u32 u6a90;                  // +0x6a90
    u8 b6a94;                   // +0x6a94
};

struct ModEntry_WEP
{
    s16 m_nNameIdx;
    u8 pad_02[6];
};

extern "C" const char g_szEmpty_WEP[];
extern "C" const char** g_ModNames_WEP;
extern "C" s32 WindowHint_Impl_Cl_WEP(void* pEnt, u32 nMask, f32 f1, f32 f2, f32 f3, void* pA, void* pB, f32 f4, f32 f5, bool bFlag, void* pA2, void* pB2, f32 f90a, f32 f90b, f32 f90c, f32 f2b, void* pOut1, void* pOut2, void* pNull);
extern "C" s32 WindowHint_Impl_Sv_WEP(void* pEnt, u32 nMask, f32 f1, f32 f2, f32 f3, void* pA, void* pB, f32 f4, f32 f5, bool bFlag, void* pA2, void* pB2, f32 f90a, f32 f90b, f32 f90c, f32 f2b, void* pOut1, void* pOut2, void* pNull);
extern "C" void NPC_BasePrecache_WEP(void* self);
extern "C" void NPC_InitShared_WEP(void* self);
extern "C" void NPC_SetModel_WEP(void* self, const char* szModel);
extern "C" void CAI_Combatant_Spawn_WEP(void* self);
extern "C" void sq_newarray_WEP(void* vm, s32 sz);
extern "C" void sq_pushstring_WEP(void* vm, const char* s, s32 len);
extern "C" void sq_arrayappend_WEP(void* vm, s32 idx);

// =========================================================================
// Already-verified Exact Matches (6 funcs, 913B)
// =========================================================================

// @decomp va=0x140a4b660 symbol=C_WeaponCopy48_Assign_140a4b660 status=cleaned name=sub_140a4b660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE C_WeaponCopy48_WEP* C_WeaponCopy48_Assign_140a4b660(C_WeaponCopy48_WEP* dst, const C_WeaponCopy48_WEP* src)
{
    dst->f00 = src->f00; dst->f04 = src->f04; dst->f08 = src->f08; dst->f0c = src->f0c;
    dst->f10 = src->f10; dst->f14 = src->f14; dst->f18 = src->f18; dst->f1c = src->f1c;
    dst->f20 = src->f20; dst->f24 = src->f24; dst->f28 = src->f28; dst->f2c = src->f2c;
    dst->f30 = src->f30; dst->f34 = src->f34; dst->f38 = src->f38; dst->f3c = src->f3c;
    dst->b40 = src->b40;
    dst->b41 = src->b41;
    dst->f44 = src->f44;
    return dst;
}

// @decomp va=0x1409cd1a0 symbol=Client_Script_GetWindowHint_1409cd1a0 status=cleaned name=Client_Script_GetWindowHint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Client_Script_GetWindowHint_1409cd1a0(void* pA, f32 f1, f32 f2, void* pB, f32 f5, f32 f6, f32 f7, void* pEnt)
{
    u64 out1[3];
    u64 out2;
    return WindowHint_Impl_Cl_WEP(pEnt, 0x200420bu, f1, f2, f7, pA, pB, f6, f5, true, pA, pB, 90.0f, 90.0f, 90.0f, f2, out1, &out2, nullptr);
}

// @decomp va=0x140f95de0 symbol=Server_Script_GetWindowHint_140f95de0 status=cleaned name=Client_Script_GetWindowHint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Server_Script_GetWindowHint_140f95de0(void* pA, f32 f1, f32 f2, void* pB, f32 f5, f32 f6, f32 f7, void* pEnt)
{
    u64 out1[3];
    u64 out2;
    return WindowHint_Impl_Sv_WEP(pEnt, 0x200420bu, f1, f2, f7, pA, pB, f6, f5, true, pA, pB, 90.0f, 90.0f, 90.0f, f2, out1, &out2, nullptr);
}

// @decomp va=0x14102d140 symbol=CNPC_Pilot_Spawn_14102d140 status=cleaned name=CNPC_Pilot::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Pilot_Spawn_14102d140(C_NPC_WEP* self)
{
    self->u6a90 = 0;
    self->b6a94 = 0;
    NPC_BasePrecache_WEP(self);
    NPC_InitShared_WEP(self);
    NPC_SetModel_WEP(self, self->m_iszModel ? self->m_iszModel : g_szEmpty_WEP);
    self->m_nCapabilities |= 0x44a0u;
    CAI_Combatant_Spawn_WEP(self);
    self->m_pSub->flags |= 2u;
}

template <u32 InfoOff, u32 BitsOff, u32 EntriesOff, u32 CountOff>
static __forceinline s32 Weapon_PushModNames_Impl_WEP(u8* self, void* vm)
{
    sq_newarray_WEP(vm, 0);
    u8* info = *(u8**)(self + InfoOff);
    for (u64 i = 0; i < *(u32*)(info + CountOff); ++i)
    {
        if (*(u32*)(self + BitsOff) & (1u << i))
        {
            s16 nameIdx = ((ModEntry_WEP*)(info + EntriesOff))[i].m_nNameIdx;
            sq_pushstring_WEP(vm, g_ModNames_WEP[nameIdx], -1);
            sq_arrayappend_WEP(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x140a58ac0 symbol=Weapon_PushModNames_Cl_140a58ac0 status=cleaned name=sub_140a58ac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_PushModNames_Cl_140a58ac0(u8* self, void* vm) { return Weapon_PushModNames_Impl_WEP<0x16b8, 0x168c, 0x2438, 0x4538>(self, vm); }
// @decomp va=0x14101bb40 symbol=Weapon_PushModNames_Sv_14101bb40 status=cleaned name=sub_14101bb40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_PushModNames_Sv_14101bb40(u8* self, void* vm) { return Weapon_PushModNames_Impl_WEP<0x15a8, 0x157c, 0x2450, 0x4550>(self, vm); }

// =========================================================================
// FP_FAM 00: Target sorting comparator by view-cone dot (2x 432B)
// =========================================================================

struct ICenterEnt_Cl_WEP
{
    VTABLE_PAD_16_WEP(c0_) VTABLE_PAD_16_WEP(c1_) VTABLE_PAD_16_WEP(c2_) VTABLE_PAD_16_WEP(c3_)
    virtual void c4_0() = 0; virtual void c4_1() = 0; virtual void c4_2() = 0; virtual void c4_3() = 0;
    virtual void c4_4() = 0; virtual void c4_5() = 0; virtual void c4_6() = 0; virtual void c4_7() = 0;
    virtual void c4_8() = 0; virtual void c4_9() = 0; virtual void c4_a() = 0; virtual void c4_b() = 0;
    virtual void c4_c() = 0; virtual void c4_d() = 0; virtual void c4_e() = 0;
    virtual Vector WorldSpaceCenter() = 0; // +0x278 (slot 79)
};

struct ICenterEnt_Sv_WEP
{
    VTABLE_PAD_16_WEP(s0_) VTABLE_PAD_16_WEP(s1_) VTABLE_PAD_16_WEP(s2_) VTABLE_PAD_16_WEP(s3_)
    VTABLE_PAD_16_WEP(s4_) VTABLE_PAD_16_WEP(s5_) VTABLE_PAD_16_WEP(s6_) VTABLE_PAD_16_WEP(s7_)
    VTABLE_PAD_16_WEP(s8_) VTABLE_PAD_16_WEP(s9_)
    virtual void sa_0() = 0; virtual void sa_1() = 0; virtual void sa_2() = 0; virtual void sa_3() = 0;
    virtual void sa_4() = 0; virtual void sa_5() = 0; virtual void sa_6() = 0; virtual void sa_7() = 0;
    virtual void sa_8() = 0;
    virtual Vector WorldSpaceCenter() = 0; // +0x548 (slot 169)
};

struct ViewConeCtx_WEP
{
    Vector m_vecOrigin; // +0x00
    Vector m_vecDir;    // +0x0c
};

extern "C" f32 g_flMinNormalizeLen_WEP;

template <typename EntT>
static __forceinline bool CmpTargetViewDot_WEP(ViewConeCtx_WEP** pCtx, EntT** ppA, EntT** ppB)
{
    ViewConeCtx_WEP* ctx = *pCtx;
    Vector posA = (*ppA)->WorldSpaceCenter();
    Vector posB = (*ppB)->WorldSpaceCenter();
    f32 ax = posA.x - ctx->m_vecOrigin.x;
    f32 ay = posA.y - ctx->m_vecOrigin.y;
    f32 az = posA.z - ctx->m_vecOrigin.z;
    f32 bx = posB.x - ctx->m_vecOrigin.x;
    f32 by = posB.y - ctx->m_vecOrigin.y;
    f32 bz = posB.z - ctx->m_vecOrigin.z;
    f32 lenA = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(ay * ay + ax * ax + az * az)));
    f32 invA = 1.0f / (lenA > g_flMinNormalizeLen_WEP ? lenA : g_flMinNormalizeLen_WEP);
    f32 dotA = (ay * invA) * ctx->m_vecDir.y + (ax * invA) * ctx->m_vecDir.x + (az * invA) * ctx->m_vecDir.z;
    f32 lenB = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(by * by + bx * bx + bz * bz)));
    f32 invB = 1.0f / (lenB > g_flMinNormalizeLen_WEP ? lenB : g_flMinNormalizeLen_WEP);
    f32 dotB = (bx * invB) * ctx->m_vecDir.x + (by * invB) * ctx->m_vecDir.y + (bz * invB) * ctx->m_vecDir.z;
    return dotA > dotB;
}

// =========================================================================
// FP_FAM 01: Capsule sweep against entity bounds (2x 413B)
// =========================================================================

extern "C" bool SweepCapsuleVsCyl_31b700_WEP(const Vector* start, const Vector* end, f32 radius, f32 height, Vector* hitPt, f32* outFrac);

template <u32 PosOff, u32 MinOff, u32 MaxOff>
static __forceinline f32 Ent_SweepCapsule_Impl_WEP(u8* self, const Vector* start, const Vector* delta, f32 maxFrac)
{
    f32 cx = start->x - *(f32*)(self + PosOff) * 0.5f;
    f32 cy = start->y - *(f32*)(self + PosOff + 4) * 0.5f;
    f32 cz = start->z - *(f32*)(self + PosOff + 8) * 0.5f;
    f32 dx = *(f32*)(self + MaxOff) - *(f32*)(self + MinOff);
    f32 dy = *(f32*)(self + MaxOff + 4) - *(f32*)(self + MinOff + 4);
    f32 dz = *(f32*)(self + MaxOff + 8) - *(f32*)(self + MinOff + 8);
    Vector relStart;
    relStart.x = start->x - cx;
    relStart.y = start->y - cy;
    relStart.z = start->z - cz;
    Vector relEnd;
    relEnd.x = (start->x + delta->x) - cx;
    relEnd.y = (start->y + delta->y) - cy;
    relEnd.z = (start->z + delta->z) - cz;
    f32 rad = (dx > dy ? dx : dy) * 0.5f;
    f32 h = dz + (maxFrac - rad) * 2.0f;
    Vector hitPt;
    f32 outFrac;
    if (SweepCapsuleVsCyl_31b700_WEP(&relStart, &relEnd, maxFrac, h, &hitPt, &outFrac))
        return outFrac;
    return maxFrac;
}

// =========================================================================
// FP_FAM 02: Spatial partition point enumeration (4x 187B)
// =========================================================================

struct PointEnumCbA_WEP
{
    void** m_pVtbl;
    bool m_bAllowed;
    u8 pad_09[7];
    const Vector* m_pPoint;
};

struct PointEnumCbB_WEP
{
    void** m_pVtbl;
    const Vector* m_pPoint;
    bool m_bAllowed;
};

struct RayBox4_WEP
{
    __m128 minX, minY, minZ;
    __m128 maxX, maxY, maxZ;
};

extern "C" void* g_VtblEnum_9d5170_WEP[];
extern "C" void* g_VtblEnum_9eaec0_WEP[];
extern "C" void* g_VtblEnum_f9c710_WEP[];
extern "C" void* g_VtblEnum_fb0380_WEP[];
extern "C" u8 g_SpatialPart_Cl_WEP[];
extern "C" u8 g_SpatialPart_Sv_WEP[];
extern "C" void SpatialPart_EnumBox_WEP(void* part, s32 mask, const RayBox4_WEP* box, s32 one, void* cb);

// =========================================================================
// FP_FAM 09: Piecewise linear tick-based gravity ramp (2x 165B)
// =========================================================================

struct GlobalVars_WEP
{
    u8 pad_00[0x28];
    f32 m_flCurTime; // +0x28
    u8 pad_2c[0x14];
    s32 m_nTickCount; // +0x40
};

extern "C" GlobalVars_WEP* g_pGlobals_Cl_WEP;
extern "C" GlobalVars_WEP* g_pGlobals_Sv_WEP;

template <u32 OutOff, u32 BaseOff>
static __forceinline void UpdateTickRamp_Impl_WEP(u8* self, GlobalVars_WEP* gp)
{
    if (!*(u8*)(self + BaseOff))
        return;
    s32 tick = gp->m_nTickCount;
    s32 endTick = *(s32*)(self + BaseOff + 0x18);
    f32 val;
    if (tick >= endTick)
    {
        val = *(f32*)(self + BaseOff + 0x1c);
    }
    else
    {
        s32 midTick = *(s32*)(self + BaseOff + 0x10);
        if (tick >= midTick)
        {
            f32 midVal = *(f32*)(self + BaseOff + 0x14);
            f32 endVal = *(f32*)(self + BaseOff + 0x1c);
            val = ((f32)(tick - midTick) / (f32)(endTick - midTick)) * (endVal - midVal) + midVal;
        }
        else if (tick >= *(s32*)(self + BaseOff + 0x08))
        {
            val = *(f32*)(self + BaseOff + 0x0c);
        }
        else
        {
            val = *(f32*)(self + BaseOff + 0x04);
        }
    }
    *(f32*)(self + OutOff) = val;
}

// @decomp va=0x1409ff2b0 symbol=Projectile_UpdateTickRamp_Cl_1409ff2b0 status=cleaned name=sub_1409ff2b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Projectile_UpdateTickRamp_Cl_1409ff2b0(u8* self)
{
    UpdateTickRamp_Impl_WEP<0x4d0, 0x2808>(self, g_pGlobals_Cl_WEP);
}

// @decomp va=0x140fc3f40 symbol=Projectile_UpdateTickRamp_Sv_140fc3f40 status=cleaned name=sub_140fc3f40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Projectile_UpdateTickRamp_Sv_140fc3f40(u8* self)
{
    UpdateTickRamp_Impl_WEP<0x398, 0x24a8>(self, g_pGlobals_Sv_WEP);
}

// =========================================================================
// FP_FAM 10: Projectile touch / impulse threshold check (2x 162B)
// =========================================================================

struct IProjTouch_Cl_WEP
{
    VTABLE_PAD_16_WEP(c0_) VTABLE_PAD_16_WEP(c1_) VTABLE_PAD_16_WEP(c2_) VTABLE_PAD_16_WEP(c3_)
    VTABLE_PAD_16_WEP(c4_) VTABLE_PAD_16_WEP(c5_) VTABLE_PAD_16_WEP(c6_) VTABLE_PAD_16_WEP(c7_)
    VTABLE_PAD_16_WEP(c8_) VTABLE_PAD_16_WEP(c9_)
    virtual void ca_0() = 0; virtual void ca_1() = 0; virtual void ca_2() = 0; virtual void ca_3() = 0;
    virtual void ca_4() = 0; virtual void ca_5() = 0;
    virtual bool IsStuckCheck() = 0; // +0x530 (slot 166)
    u8 pad_08[0x38c];
    u32 m_nFlags; // +0x394
};

struct IProjTouch_Sv_WEP
{
    VTABLE_PAD_16_WEP(s0_) VTABLE_PAD_16_WEP(s1_) VTABLE_PAD_16_WEP(s2_) VTABLE_PAD_16_WEP(s3_)
    VTABLE_PAD_16_WEP(s4_) VTABLE_PAD_16_WEP(s5_) VTABLE_PAD_16_WEP(s6_)
    virtual void s7_0() = 0; virtual void s7_1() = 0; virtual void s7_2() = 0; virtual void s7_3() = 0;
    virtual void s7_4() = 0; virtual void s7_5() = 0; virtual void s7_6() = 0;
    virtual bool IsStuckCheck() = 0; // +0x378 (slot 111)
    u8 pad_08[0xd0];
    u32 m_nFlags; // +0xd8
};

struct TouchVelData_WEP
{
    u8 pad_00[0x20];
    Vector m_vecVel; // +0x20
};

extern "C" void ProjTouch_Fast_Cl_WEP(void* self);
extern "C" void ProjTouch_Slow_Cl_WEP(void* self, const TouchVelData_WEP* data);
extern "C" void ProjTouch_Fast_Sv_WEP(void* self);
extern "C" void ProjTouch_Slow_Sv_WEP(void* self, const TouchVelData_WEP* data);

// =========================================================================
// FP_FAM 11: C_VortexSphere::KeyValue / CVortexSphere::KeyValue (2x 159B)
// =========================================================================

extern "C" f64 strtod_atof_WEP(const char* s);
extern "C" void ScriptWarn_WEP(const char* fmt, ...);
extern "C" bool BaseEnt_KeyValue_Cl_WEP(void* self, const char* key, const char* val);
extern "C" bool BaseEnt_KeyValue_Sv_WEP(void* self, const char* key, const char* val);

// =========================================================================
// FP_FAM 12: Global vector update wrappers (2x 155B)
// =========================================================================

struct GlobalVecPair_WEP
{
    u8 pad_00[0xdc];
    Vector v1; // +0xdc
    Vector v2; // +0xe8
};

extern "C" GlobalVecPair_WEP g_VecPair_Cl_WEP;
extern "C" GlobalVecPair_WEP g_VecPair_Sv_WEP;
extern "C" void UpdateVecPair_Cl_WEP(void* a1, Vector* pV1, Vector* pV2, void* pCtx, bool bOne, bool bFlag, f32 flArg);
extern "C" void UpdateVecPair_Sv_WEP(void* a1, Vector* pV1, Vector* pV2, void* pCtx, bool bOne, bool bFlag, f32 flArg);

// =========================================================================
// FP_FAM 14: Missile config param copy & clamp (2x 128B)
// =========================================================================

extern "C" void Missile_PreRefresh_Cl_WEP(u8* self);
extern "C" void Missile_PreRefresh_Sv_WEP(u8* self);

template <u32 SrcOff, u32 DstOff, void (*PreFn)(u8*)>
static __forceinline void Missile_RefreshConfig_Impl_WEP(u8* self)
{
    PreFn(self);
    *(u32*)(self + DstOff + 0x00) = *(u32*)(self + SrcOff + 0x00);
    *(u32*)(self + DstOff + 0x04) = *(u32*)(self + SrcOff + 0x04);
    *(u32*)(self + DstOff + 0x08) = *(u32*)(self + SrcOff + 0x08);
    *(u32*)(self + DstOff + 0x0c) = *(u32*)(self + SrcOff + 0x0c);
    f32 f1 = *(f32*)(self + SrcOff + 0x10);
    f32 f2 = *(f32*)(self + SrcOff + 0x14);
    *(u32*)(self + DstOff + 0x18) = *(u32*)(self + SrcOff + 0x18);
    *(f32*)(self + DstOff + 0x10) = f1 > 1.0f ? f1 : 1.0f;
    *(f32*)(self + DstOff + 0x14) = f2 > 1.0f ? f2 : 1.0f;
}

// =========================================================================
// FP_FAM 15: Weapon charge count lerp (2x 108B)
// =========================================================================

extern "C" f32 Weapon_GetChargeFrac_Cl_WEP(u8* self);
extern "C" f32 Weapon_GetChargeFrac_Sv_WEP(u8* self);

template <u32 MaxOff, u32 MinOff, f32 (*FracFn)(u8*)>
static __forceinline s32 Weapon_GetChargeCount_Impl_WEP(u8* self)
{
    s32 maxC = *(s32*)(self + MaxOff);
    if (maxC <= 0)
        return 0;
    f32 frac = FracFn(self);
    if (frac >= 1.0f)
        return maxC;
    s32 minC = *(s32*)(self + MinOff);
    return (s32)((f32)(maxC - minC) * frac + (f32)minC);
}

// @decomp va=0x140a50c50 symbol=Weapon_GetChargeCount_Cl_140a50c50 status=cleaned name=sub_140a50c50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetChargeCount_Cl_140a50c50(u8* self)
{
    return Weapon_GetChargeCount_Impl_WEP<0x1d50, 0x1d54, Weapon_GetChargeFrac_Cl_WEP>(self);
}

// @decomp va=0x1410138a0 symbol=Weapon_GetChargeCount_Sv_1410138a0 status=cleaned name=sub_1410138a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetChargeCount_Sv_1410138a0(u8* self)
{
    return Weapon_GetChargeCount_Impl_WEP<0x1cc0, 0x1cc4, Weapon_GetChargeFrac_Sv_WEP>(self);
}

// =========================================================================
// FP_FAM 16: SmartAmmo_GetFirePosition (2x 103B)
// =========================================================================

extern "C" Vector g_VecOriginZero_WEP;
extern "C" void SmartAmmo_ComputeFirePos_Cl_WEP(void* target, void* a2, Vector* outPos, Vector* outDir);
extern "C" void SmartAmmo_ComputeFirePos_Sv_WEP(void* target, void* a2, Vector* outPos, Vector* outDir);

// @decomp va=0x140a55790 symbol=SmartAmmo_GetFirePosition_Cl_140a55790 status=cleaned name=sub_140a55790 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* SmartAmmo_GetFirePosition_Cl_140a55790(void* self, Vector* __restrict out, void* target)
{
    if (!target)
    {
        ScriptWarn_WEP("SmartAmmo_GetFirePosition: No target given");
        *out = g_VecOriginZero_WEP;
        return out;
    }
    Vector pos, dir;
    SmartAmmo_ComputeFirePos_Cl_WEP(target, out, &pos, &dir);
    *out = pos;
    return out;
}

// @decomp va=0x1410186e0 symbol=SmartAmmo_GetFirePosition_Sv_1410186e0 status=cleaned name=sub_1410186e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* SmartAmmo_GetFirePosition_Sv_1410186e0(void* self, Vector* __restrict out, void* target)
{
    if (!target)
    {
        ScriptWarn_WEP("SmartAmmo_GetFirePosition: No target given");
        *out = g_VecOriginZero_WEP;
        return out;
    }
    Vector pos, dir;
    SmartAmmo_ComputeFirePos_Sv_WEP(target, out, &pos, &dir);
    *out = pos;
    return out;
}

// =========================================================================
// FP_FAM 17: SmoothStep weapon transition (2x 101B)
// =========================================================================

template <u32 DurOff, u32 EndOff>
static __forceinline f32 Weapon_SmoothStep_Impl_WEP(u8* self, f32 curTime)
{
    f32 dur = *(f32*)(self + DurOff);
    if (dur <= 0.0f)
        return 1.0f;
    f32 t = (curTime - (*(f32*)(self + EndOff) - dur)) / dur;
    f32 c0 = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()));
    f32 c1 = c0 > 1.0f ? 1.0f : c0;
    return (3.0f - (c1 + c1)) * (c1 * c1);
}

// =========================================================================
// FP_FAM 18: Entity bounding box height (2x 98B)
// =========================================================================

struct IHeightEnt_Cl_WEP
{
    VTABLE_PAD_16_WEP(h0_) VTABLE_PAD_16_WEP(h1_) VTABLE_PAD_16_WEP(h2_) VTABLE_PAD_16_WEP(h3_)
    VTABLE_PAD_16_WEP(h4_) VTABLE_PAD_16_WEP(h5_) VTABLE_PAD_16_WEP(h6_) VTABLE_PAD_16_WEP(h7_)
    VTABLE_PAD_16_WEP(h8_)
    virtual void h9_0() = 0; virtual void h9_1() = 0; virtual void h9_2() = 0; virtual void h9_3() = 0;
    virtual void h9_4() = 0; virtual void h9_5() = 0; virtual void h9_6() = 0;
    virtual bool IsPlayerCheck() = 0; // +0x4b8 (slot 151)
    u8 pad_08[0x460];
    Vector m_vecMins; // +0x468 (z at +0x470)
    Vector m_vecMaxs; // +0x474 (z at +0x47c)
    u8 pad_480[0x21b8];
    Vector m_vecPlayerMins; // +0x2638 (z at +0x2640)
    Vector m_vecPlayerMaxs; // +0x2644 (z at +0x264c)
};

struct IHeightEnt_Sv_WEP
{
    VTABLE_PAD_16_WEP(k0_) VTABLE_PAD_16_WEP(k1_) VTABLE_PAD_16_WEP(k2_) VTABLE_PAD_16_WEP(k3_)
    VTABLE_PAD_16_WEP(k4_)
    virtual void k5_0() = 0; virtual void k5_1() = 0; virtual void k5_2() = 0; virtual void k5_3() = 0;
    virtual void k5_4() = 0; virtual void k5_5() = 0; virtual void k5_6() = 0; virtual void k5_7() = 0;
    virtual void k5_8() = 0; virtual void k5_9() = 0; virtual void k5_a() = 0; virtual void k5_b() = 0;
    virtual void k5_c() = 0;
    virtual bool IsPlayerCheck() = 0; // +0x2e8 (slot 93)
    u8 pad_08[0x330];
    Vector m_vecMins; // +0x338 (z at +0x340)
    Vector m_vecMaxs; // +0x344 (z at +0x34c)
    u8 pad_350[0x62ac];
    Vector m_vecPlayerMins; // +0x65fc (z at +0x6604)
    Vector m_vecPlayerMaxs; // +0x6608 (z at +0x6610)
};

// =========================================================================
// FP_FAM 19 & 21: Weapon time & remaining cooldown (2x 90B + 2x 58B)
// =========================================================================

template <u32 AOff, u32 BOff, u32 COff, u32 DOff, u32 T0Off, u32 T1Off, u32 T2Off>
static __forceinline f32 Weapon_GetRemainingTime_Impl_WEP(u8* self, GlobalVars_WEP* gp)
{
    f32 cur = gp->m_flCurTime;
    if (*(s32*)(self + AOff) > 0 || (*(s32*)(self + BOff) == 0 && !*(u8*)(self + COff) && *(s32*)(self + DOff) > 0))
        cur = *(f32*)(self + T2Off);
    f32 t0 = *(f32*)(self + T0Off);
    f32 t1 = *(f32*)(self + T1Off);
    f32 hi = t0 < t1 ? t1 : t0;
    f32 rem = hi - cur;
    return 0.0f < rem ? rem : 0.0f;
}

template <u32 AOff, u32 BOff, u32 COff, u32 DOff, u32 T2Off>
static __forceinline f32 Weapon_GetRefTime_Impl_WEP(u8* self, GlobalVars_WEP* gp)
{
    f32 cur = gp->m_flCurTime;
    if (*(s32*)(self + AOff) > 0 || (*(s32*)(self + BOff) == 0 && !*(u8*)(self + COff) && *(s32*)(self + DOff) > 0))
        return *(f32*)(self + T2Off);
    return cur;
}

// =========================================================================
// FP_FAM 20: Clamped weapon charge fraction (2x 87B)
// =========================================================================

extern "C" f32 Weapon_RawChargeFrac_Cl_WEP(u8* self);
extern "C" f32 Weapon_RawChargeFrac_Sv_WEP(u8* self);

template <u32 AOff, u32 BOff, u32 COff, f32 (*RawFn)(u8*)>
static __forceinline f32 Weapon_ClampedCharge_Impl_WEP(u8* self)
{
    if (*(f32*)(self + AOff) == 0.0f && (*(f32*)(self + BOff) <= 0.0f || !*(u8*)(self + COff)))
        return 0.0f;
    f32 v = RawFn(self);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(v), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

// =========================================================================
// FP_FAM 22: C_Missile::vfunc_266 / CMissile::vfunc_311 (2x 54B)
// =========================================================================

extern "C" void Missile_EvalAlt_Cl_WEP(u8* self, Vector* out, f32 t);
extern "C" void Missile_EvalBase_Cl_WEP(u8* self, Vector* out, f32 t);
extern "C" void Missile_EvalAlt_Sv_WEP(u8* self, Vector* out, f32 t);
extern "C" void Missile_EvalBase_Sv_WEP(u8* self, Vector* out, f32 t);

// =========================================================================
// FP_FAM 23: Return Vector field by value (3x 25B)
// =========================================================================

// @decomp va=0x1409cbf80 symbol=Ent_GetVecA40_1409cbf80 status=cleaned name=sub_1409cbf80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* Ent_GetVecA40_1409cbf80(u8* __restrict self, Vector* __restrict out)
{
    *out = *(Vector*)(self + 0xa40);
    return out;
}

// @decomp va=0x1409cbfa0 symbol=Ent_GetVecA4C_1409cbfa0 status=cleaned name=sub_1409cbfa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* Ent_GetVecA4C_1409cbfa0(u8* __restrict self, Vector* __restrict out)
{
    *out = *(Vector*)(self + 0xa4c);
    return out;
}

// @decomp va=0x14103cb30 symbol=CNPC_SentryTurret_vfunc314_14103cb30 status=cleaned name=CNPC_SentryTurret::vfunc_314 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* CNPC_SentryTurret_vfunc314_14103cb30(u8* __restrict self, Vector* __restrict out)
{
    *out = *(Vector*)(self + 0x669c);
    return out;
}


// ============================================================================
// Batch 2B: High-Multiplier Paired FP Families (HI_FAM 04,07,10,11,15,17,18,19,20,22,24,25,26,27,28)
// ============================================================================

#define VTABLE_PAD_16_W2(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct EntInfo_Cl_W2
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x14];    // stride 0x20
};

struct EntInfo_Sv_W2
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 pad_0c[0x24];    // stride 0x30
};

extern "C" EntInfo_Cl_W2 g_ClEntList_W2[0x10000];
extern "C" EntInfo_Sv_W2 g_SvEntList_W2[0x10000];

static DECOMP_FORCEINLINE u8* ResolveClEHandle_W2(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_ClEntList_W2[(u16)h].m_SerialNumber == (h >> 16))
            return g_ClEntList_W2[(u16)h].m_pEntity;
    }
    return nullptr;
}

static DECOMP_FORCEINLINE u8* ResolveSvEHandle_W2(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_SvEntList_W2[(u16)h].m_SerialNumber == (h >> 16))
            return g_SvEntList_W2[(u16)h].m_pEntity;
    }
    return nullptr;
}

struct GlobalVars_W2
{
    u8 pad_00[0x28];
    f32 m_flCurTime; // +0x28
    u8 pad_2c[0x14];
    s32 m_nTickCount; // +0x40
    f32 m_flIntervalPerTick; // +0x44
};

extern "C" GlobalVars_W2* g_pGlobals_Cl_W2;
extern "C" GlobalVars_W2* g_pGlobals_Sv_W2;

struct Vec3_W2
{
    f32 x, y, z;
};

// --- HI_FAM 04: TargetDistCompare (2x 337B = 674B) ---
struct ITargetEnt_Cl_W2
{
    VTABLE_PAD_16_W2(a0_) VTABLE_PAD_16_W2(a1_) VTABLE_PAD_16_W2(a2_) VTABLE_PAD_16_W2(a3_)
    virtual void a4_0() = 0; virtual void a4_1() = 0; virtual void a4_2() = 0; virtual void a4_3() = 0;
    virtual void a4_4() = 0; virtual void a4_5() = 0; virtual void a4_6() = 0; virtual void a4_7() = 0;
    virtual void a4_8() = 0; virtual void a4_9() = 0; virtual void a4_a() = 0; virtual void a4_b() = 0;
    virtual void a4_c() = 0; virtual void a4_d() = 0;
    virtual const Vec3_W2* GetPos(Vec3_W2* out) = 0; // +0x270 (slot 78)
    virtual void a4_f() = 0;
    VTABLE_PAD_16_W2(a5_) VTABLE_PAD_16_W2(a6_) VTABLE_PAD_16_W2(a7_) VTABLE_PAD_16_W2(a8_)
    VTABLE_PAD_16_W2(a9_)
    virtual void aa_0() = 0; virtual void aa_1() = 0; virtual void aa_2() = 0; virtual void aa_3() = 0;
    virtual void aa_4() = 0; virtual void aa_5() = 0; virtual void aa_6() = 0; virtual void aa_7() = 0;
    virtual void aa_8() = 0;
    virtual u8* GetCombatObj() = 0; // +0x548 (slot 169)
};

struct ITargetEnt_Sv_W2
{
    VTABLE_PAD_16_W2(b0_) VTABLE_PAD_16_W2(b1_) VTABLE_PAD_16_W2(b2_) VTABLE_PAD_16_W2(b3_)
    virtual void b4_0() = 0; virtual void b4_1() = 0; virtual void b4_2() = 0; virtual void b4_3() = 0;
    virtual void b4_4() = 0; virtual void b4_5() = 0; virtual void b4_6() = 0; virtual void b4_7() = 0;
    virtual u8* GetCombatObj() = 0; // +0x240 (slot 72)
    virtual void b4_9() = 0; virtual void b4_a() = 0; virtual void b4_b() = 0;
    virtual void b4_c() = 0; virtual void b4_d() = 0; virtual void b4_e() = 0; virtual void b4_f() = 0;
    VTABLE_PAD_16_W2(b5_) VTABLE_PAD_16_W2(b6_) VTABLE_PAD_16_W2(b7_) VTABLE_PAD_16_W2(b8_)
    VTABLE_PAD_16_W2(b9_)
    virtual void ba_0() = 0; virtual void ba_1() = 0; virtual void ba_2() = 0; virtual void ba_3() = 0;
    virtual void ba_4() = 0; virtual void ba_5() = 0; virtual void ba_6() = 0; virtual void ba_7() = 0;
    virtual const Vec3_W2* GetPos(Vec3_W2* out) = 0; // +0x540 (slot 168)
};

extern "C" void* Ent_GetGroup_Cl_7d8850_W2(void* ent);
extern "C" void* Ent_GetGroup_Sv_b5e5f0_W2(void* ent);

template <typename Iface, u32 StateOff, void* (*GroupFn)(void*)>
static DECOMP_FORCEINLINE bool TargetDistCompare_W2(const Vec3_W2* const* pOrigin, Iface* const* pA, Iface* const* pB)
{
    Iface* a = *pA;
    const Vec3_W2* origin = *pOrigin;
    Iface* b = *pB;

    void* ga = GroupFn(a);
    if (ga && ga == GroupFn(b))
    {
        u8* ca = a->GetCombatObj();
        if (ca && *(s32*)(ca + StateOff) == 2)
            return true;
        u8* cb = b->GetCombatObj();
        if (cb && *(s32*)(cb + StateOff) == 2)
            return false;
    }

    Vec3_W2 tmpA, tmpB;
    const Vec3_W2* posA = a->GetPos(&tmpA);
    f32 dxA = posA->x - origin->x;
    f32 dyA = posA->y - origin->y;
    f32 dzA = posA->z - origin->z;

    const Vec3_W2* posB = b->GetPos(&tmpB);
    f32 dxB = posB->x - origin->x;
    f32 dyB = posB->y - origin->y;
    f32 dzB = posB->z - origin->z;

    f32 distSqA = (dyA * dyA + dxA * dxA) + dzA * dzA;
    f32 distSqB = (dyB * dyB + dxB * dxB) + dzB * dzB;
    return distSqB > distSqA;
}

// --- HI_FAM 10: Weapon charge fraction (2x 250B = 500B) ---
template <u32 StateOff, u32 EndTimeOff, u32 DecayFlagOff, u32 DecayDurOff, u32 StartTimeOff, u32 DelayOff, u32 ChargeDurOff>
static DECOMP_FORCEINLINE f32 Weapon_GetChargeFrac_W2(u8* self, GlobalVars_W2* globals)
{
    s32 state = *(s32*)(self + StateOff);
    if (state == 7 && *(f32*)(self + EndTimeOff) > globals->m_flCurTime)
    {
        if (state == 7 && *(f32*)(self + EndTimeOff) > globals->m_flCurTime)
        {
            f32 dur = *(f32*)(self + ChargeDurOff);
            f32 start = *(f32*)(self + EndTimeOff) - dur;
            return (globals->m_flCurTime - start) / dur;
        }
        return 0.0f / *(f32*)(self + ChargeDurOff);
    }

    if (!*(u8*)(self + DecayFlagOff))
        return 0.0f / *(f32*)(self + ChargeDurOff);

    f32 endT = *(f32*)(self + EndTimeOff);
    f32 elapsed = globals->m_flCurTime - endT;
    if (elapsed < 0.0f)
        return 0.0f;

    f32 decayDur = *(f32*)(self + DecayDurOff);
    if (decayDur == 0.0f)
        return 0.0f;

    f32 charged = (endT - *(f32*)(self + StartTimeOff)) / *(f32*)(self + ChargeDurOff);
    f32 decayed = (elapsed - *(f32*)(self + DelayOff)) / decayDur;
    if (charged < 0.0f) charged = 0.0f;
    if (charged > 1.0f) charged = 1.0f;
    if (decayed < 0.0f) decayed = 0.0f;
    if (decayed > 1.0f) decayed = 1.0f;
    f32 res = charged - decayed;
    if (res < 0.0f) res = 0.0f;
    if (res > 1.0f) res = 1.0f;
    return res;
}

// --- HI_FAM 11: Recoil table lookup (2x 239B = 478B) ---
struct RecoilEntry_W2
{
    f32 yaw;
    f32 pitch;
    f32 pad0;
    f32 pad1;
};

struct RecoilPattern_W2
{
    u8 pad_00[0x20];
    s32 m_nCount; // +0x20
    u8 pad_24[8];
    RecoilEntry_W2 m_Entries[64]; // +0x2c
    u8 pad_42c_fix[0x42c - 0x2c - 64 * 16];
};

extern "C" s32 g_nRecoilPatternCount_W2;
extern "C" u8 g_RecoilPatterns_W2[0x10000];
extern "C" f32 Weapon_GetSpreadDecay_Cl_140a57480(u8* self);
extern "C" f32 Weapon_GetSpreadDecay_Sv_14101a210(u8* self);

template <u32 PatOff, u32 StepOff, u32 ShotOff, u32 PitchScaleOff, u32 YawScaleOff, u32 AltFlagOff, u32 BitFlagOff, f32 (*DecayFn)(u8*)>
static DECOMP_FORCEINLINE f32 Weapon_GetRecoilAxis_W2(u8* self, s32 axis)
{
    s32 patIdx = *(s32*)(self + PatOff);
    if (patIdx == -1)
    {
        if (axis == 1)
        {
            if (*(u8*)(self + AltFlagOff) && (*(u8*)(self + BitFlagOff) & 1u))
                return -*(f32*)(self + YawScaleOff);
            return *(f32*)(self + YawScaleOff);
        }
        return *(f32*)(self + PitchScaleOff);
    }

    u8* pat = (patIdx >= 0 && patIdx < g_nRecoilPatternCount_W2) ? (g_RecoilPatterns_W2 + patIdx * 0x42c) : nullptr;
    f32 step = *(f32*)(self + StepOff);
    s32 shotIdx;
    if (step > 0.0f)
        shotIdx = (s32)(DecayFn(self) / step);
    else
        shotIdx = *(s32*)(self + ShotOff);

    s32 maxIdx = *(s32*)(pat + 0x20) - 1;
    if (shotIdx < maxIdx)
        maxIdx = shotIdx;
    RecoilEntry_W2 entry = *(const RecoilEntry_W2*)(pat + (s64)maxIdx * 16 + 0x2c);
    if (axis == 0)
        return entry.pitch * *(f32*)(self + PitchScaleOff);
    return entry.yaw * *(f32*)(self + YawScaleOff);
}

// --- HI_FAM 15: Decay lerp (2x 182B = 364B) ---
template <u32 RateOff, u32 BaseValOff, u32 BurstOff, u32 StateOff, u32 FlagOff, u32 CountOff, u32 LastTimeOff, u32 StartTimeOff>
static DECOMP_FORCEINLINE f32 Weapon_GetDecayedFrac_W2(u8* self, GlobalVars_W2* globals)
{
    f32 rate = *(f32*)(self + RateOff);
    f32 baseVal = *(f32*)(self + BaseValOff);
    if (rate == 0.0f)
        return baseVal;

    f32 now = globals->m_flCurTime;
    if (*(s32*)(self + BurstOff) <= 0 && *(s32*)(self + StateOff) == 0 && !*(u8*)(self + FlagOff) && *(s32*)(self + CountOff) > 0)
        now = *(f32*)(self + LastTimeOff);

    f32 startT = *(f32*)(self + StartTimeOff);
    if (startT > now)
        return baseVal;

    f32 dt = now - startT;
    f32 delta = (f32)(-1.0 / (f64)rate) * dt + baseVal;
    if (delta < 0.0f) delta = 0.0f;
    if (delta > 1.0f) delta = 1.0f;
    return delta;
}

// --- HI_FAM 17: Zoom/charge fraction clamp (2x 161B = 322B) ---
extern "C" bool Weapon_HasZoomFeature_Cl_140a59370(u8* self);
extern "C" bool Weapon_HasZoomFeature_Sv_14101c430(u8* self);
extern "C" f32 Weapon_GetSimTime_Cl_a3e670_W2(u8* self);
extern "C" f32 Weapon_GetSimTime_Sv_10038b0_W2(u8* self);

template <u32 StartInOff, u32 BaseInOff, u32 StartOutOff, u32 BaseOutOff, u32 InDurOff, u32 OutDurOff, bool (*HasFn)(u8*), f32 (*TimeFn)(u8*)>
static DECOMP_FORCEINLINE f32 Weapon_GetZoomFrac_W2(u8* self)
{
    if (!HasFn(self))
        return 0.0f;

    f32 startIn = *(f32*)(self + StartInOff);
    f32 res;
    if (startIn == 0.0f)
    {
        f32 outDur = *(f32*)(self + OutDurOff);
        if (outDur <= 0.0f)
            return 0.0f;
        res = *(f32*)(self + BaseOutOff) - ((TimeFn(self) - *(f32*)(self + StartOutOff)) / outDur);
    }
    else
    {
        f32 inDur = *(f32*)(self + InDurOff);
        if (inDur <= 0.0f)
            return 0.0f;
        res = ((TimeFn(self) - startIn) / inDur) + *(f32*)(self + BaseInOff);
    }

    if (res < 0.0f) res = 0.0f;
    if (res > 1.0f) res = 1.0f;
    return res;
}

// --- HI_FAM 18: Weapon_CanUseByPlayer (2x 154B = 308B) ---
extern "C" bool Player_HasWeapon_Cl_7d12c0_W2(u8* player, s32 weaponId);
extern "C" bool Weapon_CanCancelReload_Cl_a50fe0_W2(u8* self);
extern "C" void Weapon_CancelReload_Cl_a50ed0_W2(u8* self, s32 zero);

extern "C" bool Player_HasWeapon_Sv_b55030_W2(u8* player, s32 weaponId);
extern "C" bool Weapon_CanCancelReload_Sv_1013c30_W2(u8* self);
extern "C" void Weapon_CancelReload_Sv_1013a90_W2(u8* self, s32 zero);

template <
    u32 IdOff, u32 FlagOff, u32 StateOff, u32 PlayerStateOff, u32 TimeOff, u32 ActOff,
    GlobalVars_W2*& GlobalsRef,
    bool (*HasWpnFn)(u8*, s32), bool (*CanCancelFn)(u8*), void (*CancelFn)(u8*, s32)>
static DECOMP_FORCEINLINE bool Weapon_CanUseByPlayer_W2(u8* self, u8* player)
{
    if (!HasWpnFn(player, *(s32*)(self + IdOff)))
        return false;
    if (*(u8*)(self + FlagOff))
        return false;

    u32 state = *(u32*)(self + StateOff);
    switch (state)
    {
    case 2:
    case 4:
    case 11:
        if (*(s32*)(player + PlayerStateOff) != 4)
            return false;
        break;
    default:
        break;
    }

    if (*(f32*)(self + TimeOff) > GlobalsRef->m_flCurTime)
        return true;
    if (*(s32*)(self + ActOff) != 0x21d && CanCancelFn(self))
        CancelFn(self, 0);
    return true;
}

// --- HI_FAM 19: CCrossbowBolt::GetNextThinkDelta (2x 152B = 304B) ---
template <u32 InfoOff, u32 InfoFieldOff, u32 ActiveOff, u32 TickAOff, u32 TickBOff, u32 TickCOff>
static DECOMP_FORCEINLINE f32 CrossbowBolt_GetNextThinkDelta_W2(u8* self, GlobalVars_W2* globals)
{
    u8* info = *(u8**)(self + InfoOff);
    f32 best = *(f32*)(info + InfoFieldOff);
    if (best <= 0.0f)
        best = FLT_MAX;

    if (*(u8*)(self + ActiveOff))
    {
        s32 curTick = globals->m_nTickCount;
        if (curTick < *(s32*)(self + TickCOff))
        {
            s32 tickB = *(s32*)(self + TickBOff);
            f32 dt;
            if (curTick >= tickB)
            {
                dt = 0.0166666675f;
            }
            else
            {
                s32 tickA = *(s32*)(self + TickAOff);
                s32 diff = (curTick >= tickA) ? (tickB - curTick) : (tickA - curTick);
                dt = (f32)diff * globals->m_flIntervalPerTick;
            }
            f32 clamped = (dt > 0.0f) ? dt : 0.0166666675f;
            return (clamped < best) ? clamped : best;
        }
    }
    return best;
}

// --- HI_FAM 20 & 22: Weapon spread decay (2x 140B + 2x 126B = 532B) ---
template <u32 Val0Off, u32 Val1Off, u32 BurstOff, u32 StateOff, u32 FlagOff, u32 CountOff, u32 LastTimeOff, u32 FireTimeOff, u32 DelayOff, u32 RateOff>
static DECOMP_FORCEINLINE f32 Weapon_GetSpreadDecay2_W2(u8* self, s32 mode, GlobalVars_W2* globals)
{
    f32 val;
    if (mode == 0)
        val = *(f32*)(self + Val0Off);
    else
        val = *(f32*)(self + Val1Off);
    if (val < 1.1920929e-7f)
        return 0.0f;

    f32 now = globals->m_flCurTime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + StateOff) == 0 && !*(u8*)(self + FlagOff))) && *(s32*)(self + CountOff) > 0)
        now = *(f32*)(self + LastTimeOff);

    f32 dt = (now - *(f32*)(self + FireTimeOff)) - *(f32*)(self + DelayOff);
    if (dt <= 0.0f)
        return val;
    val -= dt * *(f32*)(self + RateOff);
    if (val <= 0.0f)
        return 0.0f;
    return val;
}

template <u32 ValOff, u32 BurstOff, u32 StateOff, u32 FlagOff, u32 CountOff, u32 LastTimeOff, u32 FireTimeOff, u32 DelayOff, u32 RateOff>
static DECOMP_FORCEINLINE f32 Weapon_GetSpreadDecay1_W2(u8* self, GlobalVars_W2* globals)
{
    f32 val = *(f32*)(self + ValOff);
    if (val < 1.1920929e-7f)
        return 0.0f;

    f32 now = globals->m_flCurTime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + StateOff) == 0 && !*(u8*)(self + FlagOff))) && *(s32*)(self + CountOff) > 0)
        now = *(f32*)(self + LastTimeOff);

    f32 dt = (now - *(f32*)(self + FireTimeOff)) - *(f32*)(self + DelayOff);
    if (dt <= 0.0f)
        return val;
    val -= dt * *(f32*)(self + RateOff);
    if (val <= 0.0f)
        return 0.0f;
    return val;
}

// --- HI_FAM 24 & 25: Float>0 + owner IsPlayer (2x 108B + 2x 102B = 420B) ---
struct ISvIsPlayer_W2
{
    VTABLE_PAD_16_W2(s0_) VTABLE_PAD_16_W2(s1_) VTABLE_PAD_16_W2(s2_) VTABLE_PAD_16_W2(s3_)
    VTABLE_PAD_16_W2(s4_)
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsPlayer() = 0; // +0x2e8
};

struct IClIsPlayer_W2
{
    VTABLE_PAD_16_W2(c0_) VTABLE_PAD_16_W2(c1_) VTABLE_PAD_16_W2(c2_) VTABLE_PAD_16_W2(c3_)
    VTABLE_PAD_16_W2(c4_) VTABLE_PAD_16_W2(c5_) VTABLE_PAD_16_W2(c6_) VTABLE_PAD_16_W2(c7_)
    VTABLE_PAD_16_W2(c8_)
    virtual void c9_0() = 0; virtual void c9_1() = 0; virtual void c9_2() = 0; virtual void c9_3() = 0;
    virtual void c9_4() = 0; virtual void c9_5() = 0; virtual void c9_6() = 0;
    virtual bool IsPlayer() = 0; // +0x4b8
};

// --- HI_FAM 26: Float time window check (2x 86B = 172B) ---
template <u32 TimeAOff, u32 TimeBOff, u32 FlagOff, u32 DurOff>
static DECOMP_FORCEINLINE bool Weapon_IsInGraceWindow_W2(u8* self, GlobalVars_W2* globals)
{
    f32 tA = *(f32*)(self + TimeAOff);
    bool active = (tA > *(f32*)(self + TimeBOff)) && (tA != 0.0f);
    if (*(u8*)(self + FlagOff))
    {
        f32 dur = *(f32*)(self + DurOff);
        if ((globals->m_flCurTime - tA < dur || !(dur > 0.0f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x140a25f50 symbol=Weapon_IsInGraceWindow_Cl_140a25f50 status=cleaned name=sub_140a25f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsInGraceWindow_Cl_140a25f50(u8* self)
{
    return Weapon_IsInGraceWindow_W2<0x164c, 0x1650, 0x1d5c, 0x1d34>(self, g_pGlobals_Cl_W2);
}

// @decomp va=0x140feab90 symbol=Weapon_IsInGraceWindow_Sv_140feab90 status=cleaned name=sub_140feab90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsInGraceWindow_Sv_140feab90(u8* self)
{
    return Weapon_IsInGraceWindow_W2<0x153c, 0x1540, 0x1ccc, 0x1ca4>(self, g_pGlobals_Sv_W2);
}

// --- HI_FAM 27: Reload cooldown check (2x 85B = 170B) ---
template <u32 FlagAOff, u32 FlagBOff, u32 FlagCOff, u32 TimeOff, u32 FlagDOff>
static DECOMP_FORCEINLINE bool Weapon_CanQuickReload_W2(u8* self, GlobalVars_W2* globals)
{
    if (*(u8*)(self + FlagAOff))
        return false;
    if (*(u8*)(self + FlagBOff))
        return false;
    if (!*(u8*)(self + FlagCOff))
    {
        f32 t = *(f32*)(self + TimeOff);
        if (t != 0.0f && !*(u8*)(self + FlagDOff))
        {
            if (globals->m_flCurTime - t > 0.75f)
                return false;
        }
    }
    return true;
}

// @decomp va=0x140a43470 symbol=Weapon_CanQuickReload_Cl_140a43470 status=cleaned name=sub_140a43470 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CanQuickReload_Cl_140a43470(u8* self)
{
    return Weapon_CanQuickReload_W2<0x13a6, 0x13a4, 0x13a5, 0x13a0, 0x19f8>(self, g_pGlobals_Cl_W2);
}

// @decomp va=0x1410073c0 symbol=Weapon_CanQuickReload_Sv_1410073c0 status=cleaned name=sub_1410073c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_CanQuickReload_Sv_1410073c0(u8* self)
{
    return Weapon_CanQuickReload_W2<0x1296, 0x1294, 0x1295, 0x1290, 0x1968>(self, g_pGlobals_Sv_W2);
}

// --- HI_FAM 28: Weapon fire mode dispatch (2x 79B = 158B) ---
extern "C" void Weapon_FireCharged_Cl_a44a70_W2(u8* self, void* a2, bool flag);
extern "C" void Weapon_FireBurst_Cl_a45100_W2(u8* self, void* a2);
extern "C" void Weapon_FireSingle_Cl_a45380_W2(u8* self, void* a2);

extern "C" void Weapon_FireCharged_Sv_1008e50_W2(u8* self, void* a2, bool flag);
extern "C" void Weapon_FireBurst_Sv_10095e0_W2(u8* self, void* a2);
extern "C" void Weapon_FireSingle_Sv_1009ab0_W2(u8* self, void* a2);

template <
    u32 ChargeOff, u32 FlagOff, u32 InfoOff, u32 StateOff, u32 BlockOff,
    void (*ChargedFn)(u8*, void*, bool), void (*BurstFn)(u8*, void*), void (*SingleFn)(u8*, void*)>
static DECOMP_FORCEINLINE void Weapon_DispatchFire_W2(u8* self, void* a2)
{
    if (*(f32*)(self + ChargeOff) != 0.0f && !*(u8*)(self + FlagOff))
    {
        ChargedFn(self, a2, true);
        return;
    }
    u8* info = *(u8**)(self + InfoOff);
    if (*(u8*)(info + 0x277) && (*(s32*)(self + StateOff) != 3 || !*(u8*)(self + BlockOff)))
        BurstFn(self, a2);
    else
        SingleFn(self, a2);
}

// @decomp va=0x140a44c20 symbol=Weapon_DispatchFire_Cl_140a44c20 status=cleaned name=sub_140a44c20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_DispatchFire_Cl_140a44c20(u8* self, void* a2)
{
    Weapon_DispatchFire_W2<0x1d34, 0x1d4c, 0x16b8, 0x27e0, 0x13a8,
        Weapon_FireCharged_Cl_a44a70_W2, Weapon_FireBurst_Cl_a45100_W2, Weapon_FireSingle_Cl_a45380_W2>(self, a2);
}

// @decomp va=0x141008fe0 symbol=Weapon_DispatchFire_Sv_141008fe0 status=cleaned name=sub_141008fe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_DispatchFire_Sv_141008fe0(u8* self, void* a2)
{
    Weapon_DispatchFire_W2<0x1ca4, 0x1cbc, 0x15a8, 0x2750, 0x1298,
        Weapon_FireCharged_Sv_1008e50_W2, Weapon_FireBurst_Sv_10095e0_W2, Weapon_FireSingle_Sv_1009ab0_W2>(self, a2);
}


// ============================================================================
// Batch 3C: Sweet-Spot FP Singletons (10 funcs, 1,967B)
// ============================================================================

struct ConVar_W3
{
    u8 pad_00[0x68];
    f32 m_flValue; // +0x68
    s32 m_nValue;  // +0x6c
};

struct GlobalVars_W3
{
    u8 pad_00[0x10];
    f32 m_flRealTime; // +0x10
    u8 pad_14[0x14];
    f32 m_flCurTime;  // +0x28
};

extern "C" GlobalVars_W3* g_pGlobals_Cl_W3;
extern "C" GlobalVars_W3* g_pGlobals_Sv_W3;
extern "C" ConVar_W3* g_pCVarDebugDraw_W3;
extern "C" ConVar_W3* g_pCVarThinkDelay_W3;
extern "C" ConVar_W3* g_pCVarMissileA_W3;
extern "C" ConVar_W3* g_pCVarMissileB_W3;

// --- 0x140fbd430 (179B): CreateAndSpawnTurret ---
extern "C" u8* CreateEntityByName_cf9780_W3(const char* cls, Vec3_W2* pos, void* ang, void* owner);
extern "C" void Ent_SetModel_b61ab0_W3(u8* ent, const char* model);
extern "C" s32 DispatchSpawn_e39180_W3(u8* ent);
extern "C" void ScriptWarnFmtTurret_W3(const char* fmt, f64 x, f64 y, f64 z, const char* model);
extern "C" void UTIL_Remove_e37010_W3(u8* ent);

// --- 0x140a048d0 (178B): C_Missile ctor ---
extern "C" void C_Projectile_Ctor_9e3b30_W3(u8* self);
extern "C" void* g_vt_Missile0_W3;
extern "C" void* g_vt_Missile10_W3;
extern "C" void* g_vt_Missile18_W3;
extern "C" void* g_vt_Missile20_W3;
extern "C" void* g_vt_Missile28_W3;

// --- 0x140fbfbd0 (188B) & 0x1409fbff0 (183B): CVortexSphere TestCollision ---
extern "C" void Vortex_GetBounds_Sv_fbf950_W3(u8* self, Vec3_W2* mins, Vec3_W2* maxs);
extern "C" void Ent_CalcAbsPos_d00790_W3(u8* self);
extern "C" Vec3_W2* Vortex_GetAng_Sv_fc1840_W3(u8* self, Vec3_W2* out);
extern "C" void Vortex_GetBounds_Cl_9fbb00_W3(u8* self, Vec3_W2* mins, Vec3_W2* maxs);
extern "C" Vec3_W2* Vortex_GetAng_Cl_9fd980_W3(u8* self, Vec3_W2* out);
extern "C" Vec3_W2* Vortex_GetOrigin_Cl_9fdac0_W3(u8* self);
extern "C" bool IntersectRayOBB_31aec0_W3(void* ray, Vec3_W2* origin, Vec3_W2* ang, Vec3_W2* mins, Vec3_W2* maxs, f32 pad, void* tr, void* pHit);

// --- 0x140a612e0 (191B): Ammo regen progress ---
extern "C" void Weapon_ResolveOwner_a61020_W3(void* ctx, u8** outWpn, void** outArg);
extern "C" f32 Weapon_GetBaseAmmoFrac_a61230_W3(u8* wpn, void* arg);
extern "C" bool Weapon_IsRegening_a59ac0_W3(u8* wpn);
extern "C" s32 Weapon_GetAmmoPool_a5a6a0_W3(u8* wpn);
extern "C" s32 Weapon_GetAmmoMax_a5a880_W3(u8* wpn, s32 pool);

// --- 0x140a49d30 (189B): Recoil pattern step ---
extern "C" s32 g_nPatternCount_W3;
extern "C" u8 g_PatternArray_W3[0x10000];
extern "C" void Pattern_Eval_a49c20_W3(u8* pat, f32 scale, s32 step, u32 flag, f32* outX, f32* outY);

// @decomp va=0x140a49d30 symbol=Weapon_StepRecoilPattern_Cl_140a49d30 status=cleaned name=sub_140a49d30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_StepRecoilPattern_Cl_140a49d30(u8* self)
{
    f32 mult = *(f32*)(self + 0x167c);
    f32* pX = (f32*)(self + 0x2a5c);
    f32* pY = (f32*)(self + 0x2a60);
    s32 patIdx = *(s32*)(self + 0x1e28);
    f32 sy = mult * *pY;
    f32 sx = mult * *pX;
    *(f32*)(self + 0x38d4) = sy;
    *(f32*)(self + 0x38d0) = sx;

    u8* pat = (patIdx >= 0 && patIdx < g_nPatternCount_W3) ? (g_PatternArray_W3 + s64(patIdx) * 0x124) : nullptr;
    if (pat)
    {
        Pattern_Eval_a49c20_W3(pat, *(f32*)(self + 0x1b48), *(s8*)(self + 0x2a64), *(u8*)(self + 0x1681), pX, pY);
        *(s8*)(self + 0x2a64) = (s8)((*(s8*)(self + 0x2a64) + 1) % *(s32*)(pat + 0x20));
    }
    else
    {
        *(u32*)pX = 0;
        *(u32*)pY = 0;
    }
}

// --- 0x140f802d0 (252B): Placement helper debug draw + think ---
extern "C" void DebugDrawSphere_b77d90_W3(Vec3_W2* pos, f32 radius, s32 r, s32 g, s32 b, bool depth, f32 dur);
extern "C" void Ent_UpdatePlacement_f82730_W3(u8* self, Vec3_W2* pos, Vec3_W2* ang);
extern "C" void Ent_SetNextThink_b5cec0_W3(u8* self, f32 nextTime, const char* ctx);

// --- 0x140a6f420 (179B): C_PhysicsObject::vfunc_43 (GetVelocityAtPoint) ---
// --- 0x140aa6360 (227B): dBodySetMass ---
struct dMass_W3
{
    __m128 row[5]; // 0x50 bytes
};

extern "C" s32 dInvertPDMatrix3_f781c0_W3(f32* src, f32* dst);

// --- 0x140a82150 (201B): dCollideBoxBox wrapper ---
extern "C" s32 dBoxBox2_f5c970_W3(void* pos1, void* rot1, void* side1, void* pos2, void* rot2, void* side2,
    Vec3_W2* normal, f32* depth, s32* retCode, s32 maxc, u8* contact, s32 skip);

// ============================================================================
// Batch 4B: Clean Paired Client/Server FP Combat Properties
// ============================================================================

// --- 0x14100d650 (154B): Server sibling of Weapon_StepRecoilPattern_Cl_140a49d30 ---
// @decomp va=0x14100d650 symbol=Weapon_StepRecoilPattern_Sv_14100d650 status=cleaned name=sub_14100d650 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_StepRecoilPattern_Sv_14100d650(u8* self)
{
    s32 patIdx = *(s32*)(self + 0x1d98);
    f32* pY = (f32*)(self + 0x29d0);
    f32* pX = (f32*)(self + 0x29cc);
    u8* pat = (patIdx >= 0 && patIdx < g_nPatternCount_W3) ? (g_PatternArray_W3 + s64(patIdx) * 0x124) : nullptr;
    if (pat)
    {
        Pattern_Eval_a49c20_W3(pat, *(f32*)(self + 0x1ab8), *(s8*)(self + 0x29d4), *(u8*)(self + 0x1571), pX, pY);
        *(s8*)(self + 0x29d4) = (s8)((*(s8*)(self + 0x29d4) + 1) % *(s32*)(pat + 0x20));
    }
    else
    {
        *(u32*)pX = 0;
        *(u32*)pY = 0;
    }
}

// --- FAM[53]: Weapon_GetSimTime (2 x 58B = 116B) ---
template <u32 BurstOff, u32 TypeOff, u32 FlagOff, u32 CntOff, u32 PredTimeOff, GlobalVars_W2*& GlobRef>
static DECOMP_FORCEINLINE f32 Weapon_GetSimTime_W4(u8* self)
{
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + TypeOff) == 0 && !*(u8*)(self + FlagOff))) && *(s32*)(self + CntOff) > 0)
        return *(f32*)(self + PredTimeOff);
    return GlobRef->m_flCurTime;
}

// --- FAM[47]: Weapon_GetCooldownRemaining (2 x 90B = 180B) ---
template <u32 BurstOff, u32 TypeOff, u32 FlagOff, u32 CntOff, u32 PredTimeOff, u32 TimeAOff, u32 TimeBOff, GlobalVars_W2*& GlobRef>
static DECOMP_FORCEINLINE f32 Weapon_GetCooldownRem_W4(u8* self)
{
    f32 now = GlobRef->m_flCurTime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + TypeOff) == 0 && !*(u8*)(self + FlagOff))) && *(s32*)(self + CntOff) > 0)
        now = *(f32*)(self + PredTimeOff);
    f32 a = *(f32*)(self + TimeAOff);
    f32 b = *(f32*)(self + TimeBOff);
    f32 hi = (a > b) ? a : b;
    f32 rem = hi - now;
    return (rem > 0.0f) ? rem : 0.0f;
}

// --- FAM[45]: Weapon_GetSmoothstepFrac (2 x 101B = 202B) ---
template <u32 DurOff, u32 EndOff>
static DECOMP_FORCEINLINE f32 Weapon_GetSmoothstep_W4(u8* self, f32 curTime)
{
    f32 dur = *(f32*)(self + DurOff);
    if (!(dur > 0.0f))
        return 1.0f;
    f32 t = (curTime - (*(f32*)(self + EndOff) - dur)) / dur;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return (3.0f - (t + t)) * (t * t);
}

// --- FAM[42]: Missile_SyncParams (2 x 128B = 256B) ---
extern "C" void Missile_BaseSync_Cl_W4(u8* self);
extern "C" void Missile_BaseSync_Sv_W4(u8* self);

template <u32 SrcOff, u32 DstOff, void (*BaseFn)(u8*)>
static DECOMP_FORCEINLINE void Missile_SyncParams_W4(u8* self)
{
    BaseFn(self);
    u32 a0 = *(u32*)(self + SrcOff + 0x00);
    f32 f1 = *(f32*)(self + SrcOff + 0x10);
    f32 f2 = *(f32*)(self + SrcOff + 0x14);
    if (f1 < 1.0f) f1 = 1.0f;
    if (f2 < 1.0f) f2 = 1.0f;
    *(u32*)(self + DstOff + 0x00) = a0;
    *(u32*)(self + DstOff + 0x04) = *(u32*)(self + SrcOff + 0x04);
    *(u32*)(self + DstOff + 0x08) = *(u32*)(self + SrcOff + 0x08);
    *(u32*)(self + DstOff + 0x0c) = *(u32*)(self + SrcOff + 0x0c);
    *(u32*)(self + DstOff + 0x18) = *(u32*)(self + SrcOff + 0x18);
    *(f32*)(self + DstOff + 0x10) = f1;
    *(f32*)(self + DstOff + 0x14) = f2;
}

// --- FAM[54]: C_Missile::vfunc_266 / CMissile::vfunc_311 (2 x 54B = 108B) ---
extern "C" void Missile_EvalPathA_Cl_W4(u8* self, Vec3_W2* out, f32 dt);
extern "C" void Missile_EvalPathB_Cl_W4(u8* self, Vec3_W2* out, f32 t);
extern "C" void Missile_EvalPathA_Sv_W4(u8* self, Vec3_W2* out, f32 dt);
extern "C" void Missile_EvalPathB_Sv_W4(u8* self, Vec3_W2* out, f32 t);

template <u32 FlagOff, u32 StartOff, void (*FnA)(u8*, Vec3_W2*, f32), void (*FnB)(u8*, Vec3_W2*, f32)>
static DECOMP_FORCEINLINE Vec3_W2* Missile_GetPathPos_W4(u8* self, Vec3_W2* out, f32 t)
{
    if (*(u8*)(self + FlagOff))
    {
        FnA(self, out, t - *(f32*)(self + StartOff));
        return out;
    }
    FnB(self, out, t);
    return out;
}

// --- FAM[34]: C_VortexSphere::KeyValue (2 x 159B = 318B) ---
extern "C" f64 CRT_atof_W4(const char* str);
extern "C" void ScriptWarnFmtDbl_W4(const char* fmt, f64 val);
extern "C" bool BaseEnt_KeyValue_Cl_W4(void* self, const char* key, const char* val);
extern "C" bool BaseEnt_KeyValue_Sv_W4(void* self, const char* key, const char* val);

template <bool (*BaseKV)(void*, const char*, const char*)>
static DECOMP_FORCEINLINE bool VortexSphere_KeyValue_W4(void* self, const char* key, const char* val)
{
    const char* target = "radius";
    u64 i = 0;
    bool eq = true;
    do
    {
        if (key[i] != target[i])
        {
            eq = false;
            break;
        }
        ++i;
    } while (i != 7);
    if (eq)
    {
        f32 r = (f32)CRT_atof_W4(val);
        if (r < 0.0f)
        {
            ScriptWarnFmtDbl_W4("Tried to set the \"radius\" of a vortex sphere to %f, which is invalid.\n", (f64)r);
            return false;
        }
    }
    return BaseKV(self, key, val);
}

// --- FAM[36]: Combat_UpdateCameraAngles (2 x 155B = 310B) ---
struct CamState_W4
{
    u8 pad_00[0xdc];
    Vec3_W2 m_Pos;  // +0xdc -> 0x142331218 - 0x14233113c = 0xdc
    Vec3_W2 m_Ang;  // +0xe8 -> 0x142331224 - 0x14233113c = 0xe8
};
extern "C" CamState_W4 g_CamState_Cl_W4;
extern "C" CamState_W4 g_CamState_Sv_W4;
extern "C" void UpdateCam_Cl_W4(void* ent, Vec3_W2* pos, Vec3_W2* ang, CamState_W4* state, bool b1, bool b2, f32 dt);
extern "C" void UpdateCam_Sv_W4(void* ent, Vec3_W2* pos, Vec3_W2* ang, CamState_W4* state, bool b1, bool b2, f32 dt);

template <CamState_W4& StateRef, void (*UpdFn)(void*, Vec3_W2*, Vec3_W2*, CamState_W4*, bool, bool, f32)>
static DECOMP_FORCEINLINE void Combat_UpdateCam_W4(void* ent, void* /*unused*/, bool flag, f32 dt)
{
    Vec3_W2 ang;
    ang.x = StateRef.m_Ang.x;
    ang.y = StateRef.m_Ang.y;
    ang.z = StateRef.m_Ang.z;
    Vec3_W2 pos = StateRef.m_Pos;
    UpdFn(ent, &pos, &ang, &StateRef, true, flag, dt);
    StateRef.m_Ang.x = ang.x;
    StateRef.m_Ang.y = ang.y;
    StateRef.m_Ang.z = ang.z;
}

// --- FAM[46]: Zipline_GetEntHeight (2 x 98B = 196B) ---
#define VTABLE_PAD_16_W4(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IHeightEnt_Cl_W4
{
    VTABLE_PAD_16_W4(c0_) VTABLE_PAD_16_W4(c1_) VTABLE_PAD_16_W4(c2_) VTABLE_PAD_16_W4(c3_)
    VTABLE_PAD_16_W4(c4_) VTABLE_PAD_16_W4(c5_) VTABLE_PAD_16_W4(c6_) VTABLE_PAD_16_W4(c7_)
    VTABLE_PAD_16_W4(c8_)
    virtual void c9_0() = 0; virtual void c9_1() = 0; virtual void c9_2() = 0; virtual void c9_3() = 0;
    virtual void c9_4() = 0; virtual void c9_5() = 0; virtual void c9_6() = 0;
    virtual bool IsPlayer() = 0; // +0x4b8 (slot 151)
};

struct IHeightEnt_Sv_W4
{
    VTABLE_PAD_16_W4(s0_) VTABLE_PAD_16_W4(s1_) VTABLE_PAD_16_W4(s2_) VTABLE_PAD_16_W4(s3_)
    VTABLE_PAD_16_W4(s4_)
    virtual void s5_0() = 0; virtual void s5_1() = 0; virtual void s5_2() = 0; virtual void s5_3() = 0;
    virtual void s5_4() = 0; virtual void s5_5() = 0; virtual void s5_6() = 0; virtual void s5_7() = 0;
    virtual void s5_8() = 0; virtual void s5_9() = 0; virtual void s5_a() = 0; virtual void s5_b() = 0;
    virtual void s5_c() = 0;
    virtual bool IsPlayer() = 0; // +0x2e8 (slot 93)
};

template <typename Iface, u32 BaseMinZ, u32 BaseMaxZ, u32 PlrMinZ, u32 PlrMaxZ>
static DECOMP_FORCEINLINE f32 Zipline_GetEntHeight_W4(Iface* ent)
{
    Iface* plr = ent->IsPlayer() ? ent : nullptr;
    Vec3_W2 mins, maxs;
    mins.z = *(f32*)((u8*)ent + BaseMinZ);
    maxs.z = *(f32*)((u8*)ent + BaseMaxZ);
    if (plr)
    {
        mins.z = *(f32*)((u8*)plr + PlrMinZ);
        maxs.z = *(f32*)((u8*)plr + PlrMaxZ);
    }
    return maxs.z - mins.z;
}

// --- FAM[38]: Weapon_CanStartAttack (2 x 138B = 276B) ---
extern "C" bool Weapon_GraceChk_Cl_W4(u8* self);
extern "C" bool Weapon_GraceChk_Sv_W4(u8* self);
extern "C" f32 Weapon_GetCooldown_Cl_W4(u8* self);
extern "C" f32 Weapon_GetCooldown_Sv_W4(u8* self);

template <u32 TypeOff, u32 StateOff, u32 DataOff, u32 FlagAOff, u32 FlagBOff, u32 FlagCOff, f32 (*CdFn)(u8*), bool (*GraceFn)(u8*)>
static DECOMP_FORCEINLINE bool Weapon_CanStartAttack_W4(u8* self)
{
    if (*(s32*)(self + TypeOff) == 3)
    {
        s32 st = *(s32*)(self + StateOff);
        if (st == 0 || st == 8)
            return true;
        u8* data = *(u8**)(self + DataOff);
        if (*(u8*)(data + 0x277) || !*(u8*)(self + FlagAOff) || *(u8*)(self + FlagBOff))
        {
            if (st == 3)
                return true;
        }
        if (st == 14)
            return !(CdFn(self) > 0.0f);
        return false;
    }
    if (*(u8*)(self + FlagCOff))
    {
        u32 st = (u32)(*(s32*)(self + StateOff) - 15);
        return st <= 3u;
    }
    return GraceFn(self);
}

// --- FAM[49]: Weapon_GetChargeFracClamped (2 x 87B = 174B) ---
extern "C" f32 Weapon_GetChargeRaw_Cl_W4(u8* self);
extern "C" f32 Weapon_GetChargeRaw_Sv_W4(u8* self);

template <u32 DurOff, u32 AltDurOff, u32 AltFlagOff, f32 (*RawFn)(u8*)>
static DECOMP_FORCEINLINE f32 Weapon_GetChargeClamped_W4(u8* self)
{
    if (*(f32*)(self + DurOff) == 0.0f && !(*(f32*)(self + AltDurOff) > 0.0f && *(u8*)(self + AltFlagOff)))
        return 0.0f;
    f32 v = RawFn(self);
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return v;
}

// --- FAM[32]: Weapon_GetRemainingChargeTime (2 x 163B = 326B) ---
extern "C" void ScriptWarnNoCharge_W4(const char* msg);

template <u32 DurOff, u32 StateOff, u32 FlagOff, bool (*GraceFn)(u8*), f32 (*RawFn)(u8*)>
static DECOMP_FORCEINLINE f32 Weapon_GetRemainingChargeTime_W4(u8* self)
{
    f32 dur = *(f32*)(self + DurOff);
    if (dur == 0.0f)
    {
        ScriptWarnNoCharge_W4("Weapon does not have a charge fire mode");
        return 0.0f;
    }
    u32 st = (u32)(*(s32*)(self + StateOff) - 5);
    if (st > 1u && !GraceFn(self) && !*(u8*)(self + FlagOff))
        return 0.0f;
    f32 elapsed = (dur > 0.0f) ? (RawFn(self) * dur) : 0.0f;
    f32 rem = dur - elapsed;
    if (rem < 0.0f) rem = 0.0f;
    if (rem > dur) rem = dur;
    return rem;
}

// --- FAM[17]: Weapon_GetChargeFracRaw (2 x 274B = 548B) ---
extern "C" f32 Weapon_GetAltCharge_Cl_W4(u8* self);
extern "C" f32 Weapon_GetAltCharge_Sv_W4(u8* self);

template <u32 AltDurOff, u32 AltFlagOff, u32 DurOff, u32 StateOff, u32 FlagOff, u32 StartOff, u32 EndOff, u32 SavedOff, u32 DecayDurOff, u32 DecayHoldOff, u32 DecayDelayOff, GlobalVars_W2*& GlobRef, f32 (*AltFn)(u8*), bool (*GraceFn)(u8*)>
static DECOMP_FORCEINLINE f32 Weapon_GetChargeFracRaw_W4(u8* self)
{
    if (*(f32*)(self + AltDurOff) > 0.0f && *(u8*)(self + AltFlagOff))
        return AltFn(self);

    f32 dur = *(f32*)(self + DurOff);
    if (dur > 0.0f)
    {
        u32 st = (u32)(*(s32*)(self + StateOff) - 5);
        if (st <= 1u || GraceFn(self) || *(u8*)(self + FlagOff))
            return (GlobRef->m_flCurTime - *(f32*)(self + StartOff)) / dur;
    }

    u32 st2 = (u32)(*(s32*)(self + StateOff) - 5);
    if (st2 <= 1u || GraceFn(self) || *(u8*)(self + FlagOff))
        return 1.0f;

    f32 decayDur = *(f32*)(self + DecayDurOff);
    if (!(decayDur > 0.0f))
        return *(f32*)(self + SavedOff);
    if (*(u8*)(self + DecayHoldOff) && *(f32*)(self + StartOff) > *(f32*)(self + EndOff))
        return *(f32*)(self + SavedOff);

    f32 dt = GlobRef->m_flCurTime - *(f32*)(self + EndOff) - *(f32*)(self + DecayDelayOff);
    if (dt < 0.0f) dt = 0.0f;
    f32 v = *(f32*)(self + SavedOff) - (dt / decayDur);
    if (!(v > 0.0f))
        return 0.0f;
    return v;
}

// --- FAM[15]: Weapon_IsInBurstWindow (2 x 278B = 556B) ---
extern "C" f32 Weapon_GetBurstFireDelay_Cl_W4(u8* self);
extern "C" f32 Weapon_GetBurstFireDelay_Sv_W4(u8* self);

template <u32 WinOff, u32 LastShotOff, u32 BurstCntOff, u32 TypeOff, u32 FlagOff, u32 PredCntOff, u32 PredTimeOff, u32 BaseDelayOff, u32 SpecFlagOff, u32 ShotCntOff, u32 MaxCntOff, u32 SkipFlagOff, u32 AddAOff, u32 AddBOff, u32 BlockOff, u32 ZeroFlagOff, u32 AbortFlagOff, u32 StateOff, GlobalVars_W2*& GlobRef, f32 (*DelayFn)(u8*)>
static DECOMP_FORCEINLINE bool Weapon_IsInBurstWindow_W4(u8* self)
{
    if (!(*(f32*)(self + WinOff) > 0.0f))
        return false;
    f32 lastShot = *(f32*)(self + LastShotOff);
    if (lastShot == 0.0f)
        return false;

    f32 now = GlobRef->m_flCurTime;
    s32 burstCnt = *(s32*)(self + BurstCntOff);
    if ((burstCnt > 0 || (*(s32*)(self + TypeOff) == 0 && !*(u8*)(self + FlagOff))) && *(s32*)(self + PredCntOff) > 0)
        now = *(f32*)(self + PredTimeOff);

    f32 delay;
    if (burstCnt == 0)
    {
        delay = *(f32*)(self + BaseDelayOff);
    }
    else
    {
        delay = DelayFn(self);
        lastShot = *(f32*)(self + LastShotOff);
    }

    f32 t = lastShot + delay;
    u32 shotCnt = *(u32*)(self + ShotCntOff);
    if (!(*(u8*)(self + SpecFlagOff) && t > now))
    {
        s32 maxCnt = *(s32*)(self + MaxCntOff);
        if (maxCnt < 0) maxCnt = 0;
        if (shotCnt >= (u32)maxCnt)
            return false;
        if (!*(u8*)(self + SkipFlagOff))
        {
            if (t + *(f32*)(self + AddAOff) + *(f32*)(self + AddBOff) >= now)
                return false;
            if (*(s32*)(self + BlockOff) != 0)
                return false;
        }
    }
    if (shotCnt == 0 && *(u8*)(self + ZeroFlagOff))
        return false;
    if (*(u8*)(self + AbortFlagOff))
        return false;
    if (*(s32*)(self + StateOff) != 0)
        return false;
    return true;
}

// --- FAM[33]: Projectile_PhysicsTouch (2 x 162B = 324B) ---
struct IProjTouch_Cl_W4
{
    VTABLE_PAD_16_W4(p0_) VTABLE_PAD_16_W4(p1_) VTABLE_PAD_16_W4(p2_) VTABLE_PAD_16_W4(p3_)
    VTABLE_PAD_16_W4(p4_) VTABLE_PAD_16_W4(p5_) VTABLE_PAD_16_W4(p6_) VTABLE_PAD_16_W4(p7_)
    VTABLE_PAD_16_W4(p8_) VTABLE_PAD_16_W4(p9_)
    virtual void pa_0() = 0; virtual void pa_1() = 0; virtual void pa_2() = 0; virtual void pa_3() = 0;
    virtual void pa_4() = 0; virtual void pa_5() = 0;
    virtual bool IsTouchingFlag() = 0; // +0x530 (slot 166)
};

struct IProjTouch_Sv_W4
{
    VTABLE_PAD_16_W4(q0_) VTABLE_PAD_16_W4(q1_) VTABLE_PAD_16_W4(q2_) VTABLE_PAD_16_W4(q3_)
    VTABLE_PAD_16_W4(q4_) VTABLE_PAD_16_W4(q5_)
    virtual void q6_0() = 0; virtual void q6_1() = 0; virtual void q6_2() = 0; virtual void q6_3() = 0;
    virtual void q6_4() = 0; virtual void q6_5() = 0; virtual void q6_6() = 0; virtual void q6_7() = 0;
    virtual void q6_8() = 0; virtual void q6_9() = 0; virtual void q6_a() = 0; virtual void q6_b() = 0;
    virtual void q6_c() = 0; virtual void q6_d() = 0; virtual void q6_e() = 0;
    virtual bool IsTouchingFlag() = 0; // +0x378 (slot 111)
};

extern "C" void Proj_OnDetach_Cl_W4(void* self);
extern "C" void Proj_OnImpact_Cl_W4(void* self, void* hit);
extern "C" void Proj_OnDetach_Sv_W4(void* self);
extern "C" void Proj_OnImpact_Sv_W4(void* self, void* hit);

template <typename Iface, u32 FlagsOff, void (*DetachFn)(void*), void (*ImpactFn)(void*, void*)>
static DECOMP_FORCEINLINE void Proj_PhysicsTouch_W4(Iface* self, u8* hit)
{
    if (self->IsTouchingFlag() && ((*(u32*)((u8*)self + FlagsOff) >> 18) & 1u))
    {
        DetachFn(self);
        return;
    }
    f32 ay = (f32)fabs((f64)*(f32*)(hit + 0x24));
    f32 ax = (f32)fabs((f64)*(f32*)(hit + 0x20));
    f32 az = (f32)fabs((f64)*(f32*)(hit + 0x28));
    f32 m = (ax > ay) ? ax : ay;
    f32 m2 = (m > az) ? m : az;
    if (m2 > 0.01f)
        ImpactFn(self, hit);
}

// --- FAM[10]: SmartAmmo_CalcLocksForTarget (2 x 310B = 620B) ---
struct ISmartTarget_Cl_W4
{
    VTABLE_PAD_16_W4(t0_)
    virtual void t1_0() = 0; virtual void t1_1() = 0; virtual void t1_2() = 0; virtual void t1_3() = 0;
    virtual void t1_4() = 0; virtual void t1_5() = 0;
    virtual s32 GetArmorType() = 0; // +0xb0 (slot 22)
    virtual void t1_7() = 0; virtual void t1_8() = 0; virtual void t1_9() = 0; virtual void t1_a() = 0;
    virtual void t1_b() = 0; virtual void t1_c() = 0; virtual void t1_d() = 0; virtual void t1_e() = 0;
    virtual void t1_f() = 0;
    VTABLE_PAD_16_W4(t2_) VTABLE_PAD_16_W4(t3_) VTABLE_PAD_16_W4(t4_) VTABLE_PAD_16_W4(t5_)
    VTABLE_PAD_16_W4(t6_) VTABLE_PAD_16_W4(t7_) VTABLE_PAD_16_W4(t8_) VTABLE_PAD_16_W4(t9_)
    VTABLE_PAD_16_W4(ta_)
    virtual void tb_0() = 0; virtual void tb_1() = 0; virtual void tb_2() = 0;
    virtual bool IsNPC() = 0;       // +0x598 (slot 179)
};

struct ISmartTarget_Sv_W4
{
    VTABLE_PAD_16_W4(u0_) VTABLE_PAD_16_W4(u1_) VTABLE_PAD_16_W4(u2_) VTABLE_PAD_16_W4(u3_)
    virtual void u4_0() = 0; virtual void u4_1() = 0; virtual void u4_2() = 0; virtual void u4_3() = 0;
    virtual void u4_4() = 0; virtual void u4_5() = 0;
    virtual bool IsNPC() = 0;       // +0x230 (slot 70)
    virtual void u4_7() = 0; virtual void u4_8() = 0; virtual void u4_9() = 0; virtual void u4_a() = 0;
    virtual void u4_b() = 0; virtual void u4_c() = 0; virtual void u4_d() = 0; virtual void u4_e() = 0;
    virtual void u4_f() = 0;
    VTABLE_PAD_16_W4(u5_) VTABLE_PAD_16_W4(u6_) VTABLE_PAD_16_W4(u7_)
    virtual void u8_0() = 0; virtual void u8_1() = 0; virtual void u8_2() = 0; virtual void u8_3() = 0;
    virtual void u8_4() = 0; virtual void u8_5() = 0; virtual void u8_6() = 0; virtual void u8_7() = 0;
    virtual void u8_8() = 0; virtual void u8_9() = 0; virtual void u8_a() = 0; virtual void u8_b() = 0;
    virtual void u8_c() = 0; virtual void u8_d() = 0;
    virtual s32 GetArmorType() = 0; // +0x470 (slot 142)
};

template <typename Iface, u32 NpcMultOff, u32 ExtraChkOff, u32 ExtraMultOff, u32 Lock1Off, u32 Dmg1Off, u32 Lock0Off, u32 Dmg0Off, u32 HpOff, u32 MaxAOff, u32 MaxBOff>
static DECOMP_FORCEINLINE f32 SmartAmmo_CalcLocks_W4(u8* self, Iface* target)
{
    f32 mult = 1.0f;
    if (target->IsNPC())
        mult = *(f32*)(self + NpcMultOff);
    if (*(f32*)(self + ExtraChkOff) > 0.0f)
        mult *= *(f32*)(self + ExtraMultOff);

    f32 locks = 0.0f;
    s32 armor = target->GetArmorType();
    if (armor == 0)
    {
        locks = *(f32*)(self + Lock0Off);
        if (locks < 0.0f)
            locks = ceilf((f32)*(s32*)((u8*)target + HpOff) / ((f32)*(s32*)(self + Dmg0Off) * mult));
    }
    else if (armor == 1)
    {
        locks = *(f32*)(self + Lock1Off);
        if (locks < 0.0f)
            locks = ceilf((f32)*(s32*)((u8*)target + HpOff) / ((f32)*(s32*)(self + Dmg1Off) * mult));
    }

    s32 maxLocks = *(s32*)(self + MaxAOff);
    if (maxLocks <= 0)
        maxLocks = *(s32*)(self + MaxBOff);
    if (maxLocks < 1)
        maxLocks = 1;
    f32 lo = (locks > 1.0f) ? locks : 1.0f;
    f32 hi = (f32)maxLocks;
    return (lo < hi) ? lo : hi;
}



// ============================================================================
// Batch 5D: Pure leaf weapon/projectile/smartammo FP functions
// ============================================================================

struct GlobalsW5 { u8 pad00[0x10]; f32 curtime; u8 pad14[0x14]; f32 simtime; u8 pad2c[0x04]; f32 frametime; u8 pad34[0x0c]; s32 tickcount; f32 interval; };
extern "C" GlobalsW5* g_pGlobalsCl_W5;
extern "C" GlobalsW5* g_pGlobalsSv_W5;
struct EntSlotCl_W5 { u8* ent; u32 serial; u32 pad[5]; };
extern "C" EntSlotCl_W5 g_EntListCl_W5[];
extern "C" void ScriptWarn_8ddb70_W5(const char* msg);

static DECOMP_FORCEINLINE u8* LookupEntCl_W5(u32 h)
{
    if (h == 0xffffffffu) return nullptr;
    EntSlotCl_W5& s = g_EntListCl_W5[h & 0xffffu];
    return (s.serial == (h >> 16)) ? s.ent : nullptr;
}

static DECOMP_FORCEINLINE f32 Clamp01_W5(f32 v)
{
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return v;
}

// --- 0x140a435b0 (250B) & 0x141007420 (250B): Weapon_GetChargeFrac ---
template <GlobalsW5*& G, u32 StateOff, u32 EndOff, u32 FlagOff, u32 DecayOff, u32 StartOff, u32 DelayOff, u32 DurOff>
static DECOMP_FORCEINLINE f32 Weapon_GetChargeFrac_W5(u8* self)
{
    s32 st = *(s32*)(self + StateOff);
    GlobalsW5* g = G;
    if (st != 7 || *(f32*)(self + EndOff) <= g->simtime)
    {
        if (*(u8*)(self + FlagOff) != 0)
        {
            f32 endT = *(f32*)(self + EndOff);
            f32 elapsed = g->simtime - endT;
            if (elapsed < 0.0f)
                return 0.0f;
            f32 decay = *(f32*)(self + DecayOff);
            if (decay == 0.0f)
                return 0.0f;
            f32 a = Clamp01_W5((endT - *(f32*)(self + StartOff)) / *(f32*)(self + DurOff));
            f32 b = Clamp01_W5((elapsed - *(f32*)(self + DelayOff)) / decay);
            return Clamp01_W5(a - b);
        }
        if (st != 7)
            return 0.0f / *(f32*)(self + DurOff);
    }
    f32 endT = *(f32*)(self + EndOff);
    f32 now = g->simtime;
    if (endT > now)
    {
        f32 dur = *(f32*)(self + DurOff);
        return (now - (endT - dur)) / dur;
    }
    return 0.0f / *(f32*)(self + DurOff);
}

// --- 0x1409f6230 (232B): SmartAmmo_CompactTargets_Cl ---
// --- 0x140fb83d0 (225B) & 0x1409f54f0 (192B): SmartAmmo_TargetLess ---
// --- 0x1409e4130 (193B): C_BaseGrenade::vfunc_259 ---
// @decomp va=0x1409e4130 symbol=C_BaseGrenade_ShiftTimers_1409e4130 status=cleaned name=C_BaseGrenade::vfunc_259 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_BaseGrenade_ShiftTimers_1409e4130(u8* self, f32 dt)
{
    GlobalsW5* g = g_pGlobalsCl_W5;
    *(f32*)(self + 0x24d0) += dt;
    s32 ticks = (s32)(dt / g->interval + 0.5f);
    if (*(s32*)(self + 0x24cc) > 0)
        *(s32*)(self + 0x24cc) += ticks;
    if (*(s32*)(self + 0x74c) >= 0)
        *(s32*)(self + 0x74c) += ticks;
    if (*(s32*)(self + 0x50c) >= 0)
        *(s32*)(self + 0x50c) += ticks;
    for (s32 i = 0; i < *(s32*)(self + 0x7a0); ++i)
    {
        u8* base = *(u8**)(self + 0x788);
        if (*(s32*)(base + (s64)i * 0x30 + 0x28) >= 0)
            *(s32*)(base + (s64)i * 0x30 + 0x28) += ticks;
        u8* base2 = *(u8**)(self + 0x788);
        if (*(s32*)(base2 + (s64)i * 0x30 + 0x24) >= 0)
            *(s32*)(base2 + (s64)i * 0x30 + 0x24) += ticks;
    }
}

// --- 0x140a54fa0 (182B): SmartAmmo_Script_SetTarget_Cl ---
// --- 0x140a57850 (182B) & 0x14101a5c0 (182B): Weapon_GetChargeDecay ---
template <GlobalsW5*& G, u32 RateOff, u32 BaseOff, u32 BurstOff, u32 AltOff, u32 FlagOff, u32 CountOff, u32 FreezeOff, u32 StartOff>
static DECOMP_FORCEINLINE f32 Weapon_GetChargeDecay_W5(u8* self)
{
    f32 rate = *(f32*)(self + RateOff);
    f32 base = *(f32*)(self + BaseOff);
    if (rate == 0.0f)
        return base;
    f32 now = G->simtime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + AltOff) == 0 && *(u8*)(self + FlagOff) == 0)) &&
        *(s32*)(self + CountOff) > 0)
    {
        now = *(f32*)(self + FreezeOff);
    }
    f32 start = *(f32*)(self + StartOff);
    if (start > now)
        return base;
    f32 v = (f32)(1.0 / (f64)rate) * (now - start) + base;
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return v;
}

// --- 0x1409ff480 (152B) & 0x140fc40c0 (152B): CrossbowBolt_GetNextThink ---
template <GlobalsW5*& G, u32 SettingsOff, u32 StepOff, u32 FlagOff, u32 EndTickOff, u32 MidTickOff, u32 StartTickOff>
static DECOMP_FORCEINLINE f32 CrossbowBolt_GetNextThink_W5(u8* self)
{
    f32 best = *(f32*)(*(u8**)(self + SettingsOff) + StepOff);
    if (best <= 0.0f)
        best = 3.4028234663852886e+38f;
    if (*(u8*)(self + FlagOff) != 0)
    {
        GlobalsW5* g = G;
        s32 tick = g->tickcount;
        if (tick < *(s32*)(self + EndTickOff))
        {
            s32 mid = *(s32*)(self + MidTickOff);
            f32 dt;
            if (tick >= mid)
            {
                dt = 0.01666666753590107f;
            }
            else
            {
                s32 start = *(s32*)(self + StartTickOff);
                s32 rem = (tick >= start) ? (mid - tick) : (start - tick);
                dt = (f32)rem * g->interval;
            }
            if (dt <= 0.0f)
                dt = 0.01666666753590107f;
            if (dt < best)
                best = dt;
        }
    }
    return best;
}

// --- 0x140a573f0 (140B) & 0x14101a180 (140B): Weapon_GetSpreadDecay ---
template <GlobalsW5*& G, u32 Val0Off, u32 Val1Off, u32 BurstOff, u32 AltOff, u32 FlagOff, u32 CountOff, u32 FreezeOff, u32 LastOff, u32 DelayOff, u32 RateOff>
static DECOMP_FORCEINLINE f32 Weapon_GetSpreadDecay_W5(u8* self, s32 ads)
{
    f32 v;
    if (ads == 0)
        v = *(f32*)(self + Val0Off);
    else
        v = *(f32*)(self + Val1Off);
    if (v < 1.1920928955078125e-07f)
        return 0.0f;
    f32 now = G->simtime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + AltOff) == 0 && *(u8*)(self + FlagOff) == 0)) &&
        *(s32*)(self + CountOff) > 0)
    {
        now = *(f32*)(self + FreezeOff);
    }
    f32 elapsed = (now - *(f32*)(self + LastOff)) - *(f32*)(self + DelayOff);
    if (!(elapsed <= 0.0f))
    {
        v -= elapsed * *(f32*)(self + RateOff);
        if (v <= 0.0f)
            return 0.0f;
    }
    return v;
}

// --- 0x140a57480 (126B) & 0x14101a210 (126B): Weapon_GetRecoilDecay ---
template <GlobalsW5*& G, u32 ValOff, u32 BurstOff, u32 AltOff, u32 FlagOff, u32 CountOff, u32 FreezeOff, u32 LastOff, u32 DelayOff, u32 RateOff>
static DECOMP_FORCEINLINE f32 Weapon_GetRecoilDecay_W5(u8* self)
{
    f32 v = *(f32*)(self + ValOff);
    if (v < 1.1920928955078125e-07f)
        return 0.0f;
    f32 now = G->simtime;
    if ((*(s32*)(self + BurstOff) > 0 || (*(s32*)(self + AltOff) == 0 && *(u8*)(self + FlagOff) == 0)) &&
        *(s32*)(self + CountOff) > 0)
    {
        now = *(f32*)(self + FreezeOff);
    }
    f32 elapsed = (now - *(f32*)(self + LastOff)) - *(f32*)(self + DelayOff);
    if (!(elapsed <= 0.0f))
    {
        v -= elapsed * *(f32*)(self + RateOff);
        if (v <= 0.0f)
            return 0.0f;
    }
    return v;
}

// @decomp va=0x140a57480 symbol=Weapon_GetRecoilDecay_Cl_140a57480 status=cleaned name=sub_140a57480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetRecoilDecay_Cl_140a57480(u8* self)
{
    return Weapon_GetRecoilDecay_W5<g_pGlobalsCl_W5, 0x1394, 0x18a4, 0x27e0, 0x19f1, 0x2a4c, 0x1310, 0x1304, 0x1f24, 0x1f28>(self);
}

// @decomp va=0x14101a210 symbol=Weapon_GetRecoilDecay_Sv_14101a210 status=cleaned name=sub_14101a210 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetRecoilDecay_Sv_14101a210(u8* self)
{
    return Weapon_GetRecoilDecay_W5<g_pGlobalsSv_W5, 0x1284, 0x1814, 0x2750, 0x1961, 0x29bc, 0x1200, 0x11f4, 0x1e94, 0x1e98>(self);
}

// --- 0x1409ebf10 (104B): C_Projectile_CheckTouchTimer_Cl ---
extern "C" f32 g_ProjTouchMinTime_W5;



// ============================================================================
// Batch 6D: Straight-line weapon / projectile / NPC / vortex / zipline FP funcs
// ============================================================================

struct Vec3_W6 { f32 x, y, z; };
struct HideBits_W6 { u32 pad : 11; u32 hidden : 1; u32 rest : 20; };

// --- 0x140a5e030 (224B): Bitfield struct operator= ---
struct WeaponFlags34_W6
{
    u32 f00, f04, f08, f0c, f10, f14, f18;
    u32 bf1c_0 : 14;
    u32 bf1c_1 : 2;
    u32 bf1c_2 : 13;
    u32 bf1c_3 : 1;
    u32 bf1c_4 : 1;
    u32 bf1c_5 : 1;
    u32 bf20_0 : 1;
    u32 bf20_1 : 14;
    u32 bf20_2 : 11;
    u32 bf20_pad : 6;
    u8 f24;
    u8 pad25[3];
    u32 f28, f2c, f30;
};

// --- 0x140fadc50 (277B) & 0x1409e7d80 (261B): Projectile align angles ---
extern "C" void Ent_UpdateAbs_d00790_W6(u8* self);
extern "C" void AngleVectors_42c150_W6(const Vec3_W6* ang, Vec3_W6* fwd);
extern "C" void VecToAngles_42c710_W6(const Vec3_W6* fwd, const Vec3_W6* up, Vec3_W6* outAng);
extern "C" void Ent_SetAbsAngles_d018f0_W6(u8* self, const Vec3_W6* ang);
extern "C" void Ent_SetAbsAngles_61eca0_W6(u8* self, const Vec3_W6* ang);

struct IHasAngles_W6
{
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
    virtual const Vec3_W6* GetAbsOrigin() = 0; // +0x40
    virtual const Vec3_W6* GetAbsAngles() = 0; // +0x48
};

// --- 0x140a0f5f0 (265B): C_Zipline_GetEndpoints ---
#define VT8_W6(p) virtual void p##0()=0; virtual void p##1()=0; virtual void p##2()=0; virtual void p##3()=0; virtual void p##4()=0; virtual void p##5()=0; virtual void p##6()=0; virtual void p##7()=0;
#define VT16_W6(p) VT8_W6(p##a_) VT8_W6(p##b_)

struct IZipline_W6
{
    VT8_W6(z0_)
    virtual const Vec3_W6* GetAbsOrigin() = 0; // +0x40 (slot 8)
    virtual void z9()=0; virtual void za()=0; virtual void zb()=0;
    virtual void zc()=0; virtual void zd()=0; virtual void ze()=0; virtual void zf()=0;
    VT16_W6(z1_) VT16_W6(z2_) VT16_W6(z3_) VT16_W6(z4_) VT16_W6(z5_) VT16_W6(z6_) VT16_W6(z7_) VT16_W6(z8_)
    VT8_W6(z9_)
    virtual void z98()=0; virtual void z99()=0; virtual void z9a()=0; virtual void z9b()=0;
    virtual bool HasSpline() = 0; // +0x4e0 (slot 156)
};
extern "C" bool Zipline_UseSplineA_a0eda0_W6(u8* self);

// --- 0x1410303b0 (209B): NPC_CheckHealthRoll_Sv ---
struct ConVarInt_W6 { u8 pad[0x6c]; s32 val; };
extern "C" ConVarInt_W6* g_pCvarMinHpPct_W6;
extern "C" ConVarInt_W6* g_pCvarChance_W6;
struct IRandomInt_W6
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 RandomInt(s32 lo, s32 hi); // +0x18 (slot 3)
};
extern "C" IRandomInt_W6 g_RandStream_W6;

// @decomp va=0x1410303b0 symbol=NPC_CheckHealthRoll_Sv_1410303b0 status=cleaned name=sub_1410303b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool NPC_CheckHealthRoll_Sv_1410303b0(u8* npc)
{
    s32 pct = (s32)(((f32)*(s32*)(npc + 0x48c) / (f32)*(s32*)(npc + 0x488)) * 100.0f);
    s32 minPct = g_pCvarMinHpPct_W6->val;
    if (pct <= minPct)
        return true;
    s32 ch = g_pCvarChance_W6->val;
    if (ch < 0) ch = 0;
    else if (ch > 100) ch = 100;
    s32 roll = (&g_RandStream_W6)->RandomInt(0, 100);
    s32 thresh = (s32)(((f32)(ch - 100) / (f32)(100 - minPct)) * (f32)(pct - minPct) + 100.0f);
    return roll < thresh;
}

// --- 0x1409c6be0 (198B): Quat_PushBasisVectors ---
extern "C" void QuatToMat3x4_42e410_W6(const f32* quat, f32* outMat);
extern "C" void PushBasis_5a8bf0_W6(void* ctx, s32 zero, const Vec3_W6* fwd, const Vec3_W6* left, const Vec3_W6* up);

// --- 0x1409c9330 (187B): C_PredictedFirstPersonProxy::vfunc_24 ---
struct IFppEnt_W6
{
    VT8_W6(f0_)
    virtual const Vec3_W6* GetOrigin() = 0; // +0x40
    virtual const Vec3_W6* GetAngles() = 0; // +0x48
    virtual void f10()=0; virtual void f11()=0; virtual void f12()=0; virtual void f13()=0; virtual void f14()=0; virtual void f15()=0;
    VT16_W6(f2_) VT8_W6(f3_)
    virtual void f38()=0; virtual void f39()=0; virtual void f3a()=0; virtual void f3b()=0; virtual void f3c()=0; virtual void f3d()=0;
    virtual void AdjustPose(Vec3_W6* pos, Vec3_W6* ang) = 0; // +0x170 (slot 46)
};
extern "C" void AnglesToMat_42cfc0_W6(const Vec3_W6* ang, f32* outMat);

// --- 0x1409fbff0 (183B) & 0x140fbfbd0 (188B): VortexSphere trace ---
extern "C" void Vortex_GetBoundsCl_9fbb00_W6(u8* self, Vec3_W6* mins, Vec3_W6* maxs);
extern "C" Vec3_W6* Vortex_GetAnglesCl_9fd980_W6(u8* self, Vec3_W6* out);
extern "C" Vec3_W6* Vortex_GetOriginCl_9fdac0_W6(u8* self);
extern "C" void Vortex_GetBoundsSv_fbf950_W6(u8* self, Vec3_W6* mins, Vec3_W6* maxs);
extern "C" Vec3_W6* Vortex_GetAnglesSv_fc1840_W6(u8* self, Vec3_W6* out);
extern "C" bool IntersectRayOBB_31aec0_W6(void* ray, const Vec3_W6* org, const Vec3_W6* ang, const Vec3_W6* mins, const Vec3_W6* maxs, f32 tol, u8* tr, void* trTail);

// --- 0x140a048d0 (178B): C_Missile::Ctor ---
extern "C" void BaseProj_Ctor_9e3b30_W6(u8* self);
extern "C" void* g_MissileVtbl0_W6;
extern "C" void* g_MissileVtbl1_W6;
extern "C" void* g_MissileVtbl2_W6;
extern "C" void* g_MissileVtbl3_W6;
extern "C" void* g_MissileVtbl4_W6;
struct ConVarF32_W6 { u8 pad[0x68]; f32 val; };
extern "C" ConVarF32_W6* g_pCvarMissileA_W6;
extern "C" ConVarF32_W6* g_pCvarMissileB_W6;

// --- 0x1409dfb40 (162B): C_Missile_SetTarget ---
struct IClientOnly_W6
{
    VT16_W6(c0_) VT16_W6(c1_) VT16_W6(c2_) VT16_W6(c3_) VT16_W6(c4_) VT16_W6(c5_) VT16_W6(c6_)
    VT8_W6(c7_)
    virtual bool IsClientOnly() = 0; // +0x3c0 (slot 120)
};
extern "C" Vec3_W6 g_VecZero_W6;

// --- 0x140fb19f0 (131B): CCollisionProperty_UpdateBounds ---
extern "C" void SetCollisionBounds_b73330_W6(u8* col, const Vec3_W6* mins, const Vec3_W6* maxs);

// --- 0x140a3fa00 (114B): Weapon_ResetBurstTime_Cl ---
extern "C" f32 Weapon_GetBurstOffset_a58fb0_W6(u8* self);

// --- 0x1409fda30 (91B): C_VortexSphere::vfunc_6 ---
extern "C" void BaseEnt_OnDataChanged_61de50_W6(u8* self, s32 type);
extern "C" void Vortex_PostData_7f17d0_W6(u8* sub);
struct IVortexClient_W6
{
    VT16_W6(v0_) VT16_W6(v1_) VT16_W6(v2_) VT16_W6(v3_) VT16_W6(v4_) VT16_W6(v5_) VT16_W6(v6_)
    virtual void v70()=0; virtual void v71()=0; virtual void v72()=0; virtual void v73()=0;
    virtual void SetCreateTime(f32 t) = 0; // +0x3a0 (slot 116)
};

// --- 0x140fd3a50 (76B): Zipline_ScheduleThink_Sv ---
extern "C" void* CZipline_GetLinked_fd2940_W6(u8* self);
extern "C" bool CZipline_NeedsThink_fd2a40_W6(u8* self);
extern "C" void Ent_SetNextThink_b5cec0_W6(u8* self, f32 time, const char* ctx);

// @decomp va=0x140fd3a50 symbol=Zipline_ScheduleThink_Sv_140fd3a50 status=cleaned name=sub_140fd3a50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Zipline_ScheduleThink_Sv_140fd3a50(u8* self)
{
    if (!CZipline_GetLinked_fd2940_W6(self) && CZipline_NeedsThink_fd2a40_W6(self))
    {
        Ent_SetNextThink_b5cec0_W6(self, g_pGlobalsSv_W5->curtime, nullptr);
        *(f32*)(self + 0x80) = g_pGlobalsSv_W5->curtime;
    }
}

// --- 0x140f964e0 (59B): CWallrunCurve::vfunc_34 ---
extern "C" void BaseEnt_Activate_ce57b0_W6(u8* self);
extern "C" void Wallrun_DrawDebug_f96520_W6(u8* self, f32 a2, f32 a3, f32 a4, f32 duration);
extern "C" ConVarInt_W6* g_pCvarWallrunDebug_W6;

// --- 0x14101bf40 (53B): Weapon_GetNextBurstTime_Sv ---
extern "C" f32 Weapon_GetFireRate_101be50_W6(u8* self);

// @decomp va=0x14101bf40 symbol=Weapon_GetNextBurstTime_Sv_14101bf40 status=cleaned name=sub_14101bf40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetNextBurstTime_Sv_14101bf40(u8* self)
{
    f32 rate = Weapon_GetFireRate_101be50_W6(self);
    f32 inv = (rate != 0.0f) ? (1.0f / rate) : 0.0f;
    return inv + *(f32*)(self + 0x180c);
}

// --- 0x140a1b010 (121B) & 0x140a1b090 (93B): ScriptCallback 3-arg / 2-arg ---
struct ScriptArg_W6 { union { u64 ptr; f32 flt; }; u32 pad; u32 type; };
extern "C" void SQ_InvokeCallback_1055bf0_W6(void* vm, void* fn, ScriptArg_W6* args, s32 argc, void* ret, void* zero);


// ============================================================================
// Batch 7B: Floating-Point Paired Cl/Sv Templates & Leaf Predicates (/fp:precise)
// ============================================================================

#include <intrin.h>

#define V16_B7P(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct IEntCenterCl_B7P
{
    V16_B7P(c0_) V16_B7P(c1_) V16_B7P(c2_) V16_B7P(c3_)
    virtual void c4_0() = 0; virtual void c4_1() = 0; virtual void c4_2() = 0; virtual void c4_3() = 0;
    virtual void c4_4() = 0; virtual void c4_5() = 0; virtual void c4_6() = 0; virtual void c4_7() = 0;
    virtual void c4_8() = 0; virtual void c4_9() = 0; virtual void c4_a() = 0; virtual void c4_b() = 0;
    virtual void c4_c() = 0; virtual void c4_d() = 0;
    virtual Vector* GetPos(Vector* out) = 0;    // +0x270 (slot 78)
    virtual Vector* GetCenter(Vector* out) = 0; // +0x278 (slot 79)
    V16_B7P(c5_) V16_B7P(c6_) V16_B7P(c7_) V16_B7P(c8_) V16_B7P(c9_)
    virtual void ca_0() = 0; virtual void ca_1() = 0; virtual void ca_2() = 0; virtual void ca_3() = 0;
    virtual void ca_4() = 0; virtual void ca_5() = 0; virtual void ca_6() = 0; virtual void ca_7() = 0;
    virtual void ca_8() = 0;
    virtual u8* GetCombatOwner() = 0; // +0x548 (slot 169)
};

struct IEntCenterSv_B7P
{
    V16_B7P(s0_) V16_B7P(s1_) V16_B7P(s2_) V16_B7P(s3_)
    virtual void s4_0() = 0; virtual void s4_1() = 0; virtual void s4_2() = 0; virtual void s4_3() = 0;
    virtual void s4_4() = 0; virtual void s4_5() = 0; virtual void s4_6() = 0; virtual void s4_7() = 0;
    virtual u8* GetCombatOwner() = 0; // +0x240 (slot 72)
    virtual void s4_9() = 0; virtual void s4_a() = 0; virtual void s4_b() = 0; virtual void s4_c() = 0;
    virtual void s4_d() = 0; virtual void s4_e() = 0; virtual void s4_f() = 0;
    V16_B7P(s5_) V16_B7P(s6_) V16_B7P(s7_) V16_B7P(s8_) V16_B7P(s9_)
    virtual void sa_0() = 0; virtual void sa_1() = 0; virtual void sa_2() = 0; virtual void sa_3() = 0;
    virtual void sa_4() = 0; virtual void sa_5() = 0; virtual void sa_6() = 0; virtual void sa_7() = 0;
    virtual Vector* GetPos(Vector* out) = 0;    // +0x540 (slot 168)
    virtual Vector* GetCenter(Vector* out) = 0; // +0x548 (slot 169)
};

struct GlobalVars_B7P
{
    u8  pad_00[0x28];
    f32 m_flCurTime; // +0x28
    u8  pad_2c[0x3c];
    f32 m_flVal68;   // +0x68
};

struct AimRef_B7P
{
    Vector origin;
    Vector dir;
};

struct CapsuleHit_B7P
{
    u8  pad_00[0x18];
    f32 frac;
};

struct RecoilPattern_B7P
{
    u8  pad_00[0x20];
    s32 count;         // +0x20
    u8  pad_24[0x08];
    u8  entries[0x400]; // +0x2c
};

struct GlobalMoveState_B7P
{
    Vector a;
    Vector b;
};

extern "C" GlobalVars_B7P* g_pGlobals_B7P;
extern "C" GlobalVars_B7P* g_pConVar_B7P;
extern "C" void ScriptWarn_B7P(const char* fmt, ...);
extern "C" void Titan_BaseNotify_B7P(void* self, void* a2, void* a3);
extern "C" f32 g_flMinNormEps_B7P;
extern "C" bool IntersectRayCapsule_B7P(const Vector* start, const Vector* end, f32 radius, f32 height, CapsuleHit_B7P* outHit, f32* outExtra);
extern "C" void* Ent_GetGroupKey_B7P(void* ent);
extern "C" f32 Weapon_GetBurstInterval_B7P(void* wpn);
extern "C" s32 g_nRecoilPatternCount_B7P;
extern "C" u8 g_RecoilPatterns_B7P[];
extern "C" f32 Weapon_GetRecoilTime_B7P(void* wpn);
extern "C" bool Weapon_CanZoom_B7P(void* wpn);
extern "C" f32 Weapon_GetTime_B7P(void* wpn);
extern "C" GlobalMoveState_B7P g_MoveState_B7P;
extern "C" u8 g_MoveCfg_B7P[];
extern "C" void Combat_StepVec_B7P(void* ctx, Vector* v1, Vector* v2, void* cfg, bool b1, bool b2, f32 dt);
extern "C" void Missile_BaseInit_B7P(void* self);
extern "C" f32 Weapon_GetRawChargeFrac_B7P(void* wpn);

// --- 10 Small /fp:precise Functions Moved from shared_combat_ops.cpp (348B) ---

// @decomp va=0x14102f6d0 symbol=CNPC_Titan_vfunc469_14102f6d0 status=cleaned name=CNPC_Titan::vfunc_469 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CNPC_Titan_vfunc469_14102f6d0(void* self, const u8* info)
{
    (void)self;
    return *(const f32*)(info + 0x38) > g_pConVar_B7P->m_flVal68;
}

// @decomp va=0x140a43510 symbol=Weapon_HasSustainedFire_140a43510 status=cleaned name=sub_140a43510 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasSustainedFire_140a43510(const u8* wpn)
{
    return *(const f32*)(wpn + 0x1de8) > 0.0f;
}

// @decomp va=0x140aa5900 symbol=Phys_CmpZ_140aa5900 status=cleaned name=sub_140aa5900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Phys_CmpZ_140aa5900(const f32* a, const f32* b)
{
    return a[2] > b[2];
}

// @decomp va=0x1409fa770 symbol=Combat_CmpFloat14_1409fa770 status=cleaned name=sub_1409fa770 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Combat_CmpFloat14_1409fa770(const u8* a, const u8* b)
{
    f32 fb = *(const f32*)(b + 0x14);
    f32 fa = *(const f32*)(a + 0x14);
    if (fa > fb)
        return 1;
    return (fa < fb) ? -1 : 0;
}

// @decomp va=0x14102de10 symbol=CNPC_Titan_vfunc425_14102de10 status=cleaned name=CNPC_Titan::vfunc_425 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Titan_vfunc425_14102de10(u8* self, void* a2, const u8* other)
{
    if (other)
    {
        if (*(f32*)(self + 0x364) > *(const f32*)(other + 0x364))
            *(u32*)(self + 0x5bfc) |= 0x200u;
        else
            *(u32*)(self + 0x5bfc) &= ~0x200u;
    }
    Titan_BaseNotify_B7P(self, a2, (void*)other);
}

// @decomp va=0x140a43710 symbol=Weapon_HasSustainedAlt_140a43710 status=cleaned name=sub_140a43710 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasSustainedAlt_140a43710(const u8* wpn)
{
    return *(const f32*)(wpn + 0x1de8) > 0.0f && wpn[0x1df7] != 0;
}

// @decomp va=0x140a434e0 symbol=Weapon_HasChargeFire_140a434e0 status=cleaned name=sub_140a434e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_HasChargeFire_140a434e0(const u8* wpn)
{
    return *(const f32*)(wpn + 0x1d34) != 0.0f;
}

// @decomp va=0x140a507a0 symbol=Weapon_IsChargeReady_140a507a0 status=cleaned name=sub_140a507a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsChargeReady_140a507a0(const u8* wpn)
{
    f32 t = *(const f32*)(wpn + 0x165c);
    return t == -1.0f || t > g_pGlobals_B7P->m_flCurTime;
}

// @decomp va=0x140a507d0 symbol=Weapon_IsFullChargeHeld_140a507d0 status=cleaned name=sub_140a507d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsFullChargeHeld_140a507d0(const u8* wpn)
{
    return wpn[0x1d5e] != 0 && *(const f32*)(wpn + 0x1654) == 1.0f;
}

// --- REP[05]: 2x 432B = 864B Target_CompareAimDot ---
template <typename IEnt>
static __forceinline bool Target_CompareAimDot_Impl_B7P(const AimRef_B7P** pRef, IEnt** ppA, IEnt** ppB)
{
    const AimRef_B7P* ref = *pRef;
    IEnt* a = *ppA;
    IEnt* b = *ppB;
    Vector ca, cb;
    a->GetCenter(&ca);
    b->GetCenter(&cb);
    f32 dax = ca.x - ref->origin.x;
    f32 day = ca.y - ref->origin.y;
    f32 daz = ca.z - ref->origin.z;
    f32 dbx = cb.x - ref->origin.x;
    f32 dby = cb.y - ref->origin.y;
    f32 dbz = cb.z - ref->origin.z;
    f32 la = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(day * day + dax * dax + daz * daz)));
    f32 ma = (la > g_flMinNormEps_B7P) ? la : g_flMinNormEps_B7P;
    f32 invA = 1.0f / ma;
    f32 dotA = (day * invA) * ref->dir.y + (dax * invA) * ref->dir.x + (daz * invA) * ref->dir.z;
    f32 lb = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dby * dby + dbx * dbx + dbz * dbz)));
    f32 mb = (lb > g_flMinNormEps_B7P) ? lb : g_flMinNormEps_B7P;
    f32 invB = 1.0f / mb;
    f32 dotB = (dbx * invB) * ref->dir.x + (dby * invB) * ref->dir.y + (dbz * invB) * ref->dir.z;
    return dotA > dotB;
}

// --- REP[06]: 2x 413B = 826B Entity_IntersectRayCapsule ---
template <u32 PosOff, u32 MinsOff, u32 MaxsOff>
static __forceinline f32 Ent_IntersectRayCapsule_Impl_B7P(const u8* ent, const Vector* start, const Vector* delta, f32 maxT)
{
    f32 cx = start->x - *(const f32*)(ent + PosOff) * 0.5f;
    f32 cy = start->y - *(const f32*)(ent + PosOff + 4) * 0.5f;
    f32 cz = start->z - *(const f32*)(ent + PosOff + 8) * 0.5f;
    Vector relStart;
    relStart.x = start->x - cx;
    relStart.y = start->y - cy;
    relStart.z = start->z - cz;
    Vector relEnd;
    relEnd.x = (start->x + delta->x) - cx;
    relEnd.y = (start->y + delta->y) - cy;
    relEnd.z = (start->z + delta->z) - cz;
    f32 sx = *(const f32*)(ent + MaxsOff) - *(const f32*)(ent + MinsOff);
    f32 sy = *(const f32*)(ent + MaxsOff + 4) - *(const f32*)(ent + MinsOff + 4);
    f32 sz = *(const f32*)(ent + MaxsOff + 8) - *(const f32*)(ent + MinsOff + 8);
    f32 r = ((sx > sy) ? sx : sy) * 0.5f;
    f32 h = sz + (maxT - r) * 2.0f;
    CapsuleHit_B7P hit;
    f32 extra;
    if (IntersectRayCapsule_B7P(&relStart, &relEnd, maxT, h, &hit, &extra))
        return hit.frac;
    return maxT;
}

// --- REP[08]: 2x 337B = 674B Target_CompareDistance ---
template <typename IEnt, u32 OwnerStateOff>
static __forceinline bool Target_CompareDistance_Impl_B7P(const Vector** pOrigin, IEnt** ppA, IEnt** ppB)
{
    const Vector* org = *pOrigin;
    IEnt* a = *ppA;
    IEnt* b = *ppB;
    void* grpA = Ent_GetGroupKey_B7P(a);
    if (grpA && grpA == Ent_GetGroupKey_B7P(b))
    {
        u8* oa = a->GetCombatOwner();
        if (oa && *(s32*)(oa + OwnerStateOff) == 2)
            return true;
        u8* ob = b->GetCombatOwner();
        if (ob && *(s32*)(ob + OwnerStateOff) == 2)
            return false;
    }
    Vector tmpA, tmpB;
    Vector* pa = a->GetPos(&tmpA);
    f32 dax = pa->x - org->x;
    f32 day = pa->y - org->y;
    f32 daz = pa->z - org->z;
    Vector* pb = b->GetPos(&tmpB);
    f32 dbx = pb->x - org->x;
    f32 dby = pb->y - org->y;
    f32 dbz = pb->z - org->z;
    f32 da2 = day * day + dax * dax + daz * daz;
    f32 db2 = dby * dby + dbx * dbx + dbz * dbz;
    return db2 > da2;
}

// --- REP[11]: 2x 278B = 556B Weapon_CanRefireBurst ---
template <u32 Off1ba0, u32 Off1304, u32 Off18a4, u32 Off27e0, u32 Off19f1, u32 Off2a4c, u32 Off1310, u32 Off189c, u32 Off1b87, u32 Off1334, u32 Off1b58, u32 Off1bb0, u32 Off1ba4, u32 Off1e64, u32 Off1670, u32 Off26fc, u32 Off134a, u32 Off13fc>
static __forceinline bool Weapon_CanRefireBurst_Impl_B7P(u8* wpn)
{
    if (!(*(f32*)(wpn + Off1ba0) > 0.0f))
        return false;
    f32 lastTime = *(f32*)(wpn + Off1304);
    if (lastTime == 0.0f)
        return false;
    f32 curTime = g_pGlobals_B7P->m_flCurTime;
    s32 burstCnt = *(s32*)(wpn + Off18a4);
    if ((burstCnt > 0 || (*(s32*)(wpn + Off27e0) == 0 && wpn[Off19f1] == 0)) && *(s32*)(wpn + Off2a4c) > 0)
        curTime = *(f32*)(wpn + Off1310);
    f32 interval;
    if (burstCnt == 0)
    {
        interval = *(f32*)(wpn + Off189c);
    }
    else
    {
        interval = Weapon_GetBurstInterval_B7P(wpn);
        lastTime = *(f32*)(wpn + Off1304);
    }
    f32 endTime = lastTime + interval;
    u32 clip = *(u32*)(wpn + Off1334);
    if (wpn[Off1b87] == 0 || !(endTime > curTime))
    {
        s32 maxClip = *(s32*)(wpn + Off1b58);
        if (maxClip < 0)
            maxClip = 0;
        if (clip >= (u32)maxClip)
            return false;
        if (wpn[Off1bb0] == 0)
        {
            if (!(endTime + *(f32*)(wpn + Off1ba4) + *(f32*)(wpn + Off1e64) < curTime))
                return false;
            if (*(s32*)(wpn + Off1670) != 0)
                return false;
        }
    }
    if (clip == 0 && wpn[Off26fc] != 0)
        return false;
    if (wpn[Off134a] != 0)
        return false;
    if (*(s32*)(wpn + Off13fc) != 0)
        return false;
    return true;
}

// --- REP[16]: 2x 239B = 478B Weapon_GetRecoilKick ---
struct RecoilEntry_B7P { f32 x, y, z, w; };

template <u32 PatIdxOff, u32 StepTimeOff, u32 ShotIdxOff, u32 ScaleYOff, u32 ScaleXOff, u32 FlipCfgOff, u32 FlipBitOff>
static __forceinline f32 Weapon_GetRecoilKick_Impl_B7P(u8* wpn, s32 axis)
{
    s32 patIdx = *(s32*)(wpn + PatIdxOff);
    if (patIdx == -1)
    {
        if (axis == 1)
        {
            if (wpn[FlipCfgOff] != 0 && (wpn[FlipBitOff] & 1u) != 0)
                return -*(f32*)(wpn + ScaleXOff);
            return *(f32*)(wpn + ScaleXOff);
        }
        return *(f32*)(wpn + ScaleYOff);
    }
    u8* pat;
    if (patIdx < 0 || patIdx >= g_nRecoilPatternCount_B7P)
        pat = nullptr;
    else
        pat = g_RecoilPatterns_B7P + patIdx * 0x42c;
    f32 stepTime = *(f32*)(wpn + StepTimeOff);
    s32 idx;
    if (stepTime > 0.0f)
        idx = (s32)(Weapon_GetRecoilTime_B7P(wpn) / stepTime);
    else
        idx = *(s32*)(wpn + ShotIdxOff);
    s32 maxIdx = *(s32*)(pat + 0x20) - 1;
    if (idx < maxIdx)
        maxIdx = idx;
    RecoilEntry_B7P e = *(const RecoilEntry_B7P*)(pat + (s64)maxIdx * 16 + 0x2c);
    if (axis == 0)
        return e.y * *(f32*)(wpn + ScaleYOff);
    return e.x * *(f32*)(wpn + ScaleXOff);
}

// --- REP[24]: 2x 161B = 322B Weapon_GetZoomFrac ---
template <u32 StartTimeOff, u32 OutDurOff, u32 OutBaseOff, u32 OutTimeOff, u32 InDurOff, u32 InBaseOff>
static __forceinline f32 Weapon_GetZoomFrac_Impl_B7P(u8* wpn)
{
    if (!Weapon_CanZoom_B7P(wpn))
        return 0.0f;
    f32 startT = *(f32*)(wpn + StartTimeOff);
    f32 frac;
    if (startT == 0.0f)
    {
        f32 dur = *(f32*)(wpn + OutDurOff);
        if (dur <= 0.0f)
            return 0.0f;
        frac = *(f32*)(wpn + OutBaseOff) - (Weapon_GetTime_B7P(wpn) - *(f32*)(wpn + OutTimeOff)) / dur;
    }
    else
    {
        f32 dur = *(f32*)(wpn + InDurOff);
        if (dur <= 0.0f)
            return 0.0f;
        frac = (Weapon_GetTime_B7P(wpn) - startT) / dur + *(f32*)(wpn + InBaseOff);
    }
    if (frac < 0.0f)
        frac = 0.0f;
    if (frac > 1.0f)
        frac = 1.0f;
    return frac;
}

// --- REP[26]: 2x 155B = 310B Combat_UpdateGlobalVec ---
static __forceinline void Combat_UpdateGlobalVec_Impl_B7P(void* ctx, void* unused, bool flag, f32 dt)
{
    (void)unused;
    Vector v1 = g_MoveState_B7P.a;
    Vector v2 = g_MoveState_B7P.b;
    Combat_StepVec_B7P(ctx, &v1, &v2, g_MoveCfg_B7P, true, flag, dt);
    g_MoveState_B7P.b = v2;
}

// --- REP[36]: 2x 128B = 256B Missile_InitSettings ---
template <u32 SrcBase, u32 DstBase>
static __forceinline void Missile_InitSettings_Impl_B7P(u8* self)
{
    Missile_BaseInit_B7P(self);
    f32 v1 = *(f32*)(self + SrcBase + 0x10);
    f32 v2 = *(f32*)(self + SrcBase + 0x14);
    f32 m1 = (v1 > 1.0f) ? v1 : 1.0f;
    f32 m2 = (v2 > 1.0f) ? v2 : 1.0f;
    *(u32*)(self + DstBase + 0x00) = *(u32*)(self + SrcBase + 0x00);
    *(u32*)(self + DstBase + 0x04) = *(u32*)(self + SrcBase + 0x04);
    *(u32*)(self + DstBase + 0x08) = *(u32*)(self + SrcBase + 0x08);
    *(u32*)(self + DstBase + 0x0c) = *(u32*)(self + SrcBase + 0x0c);
    *(u32*)(self + DstBase + 0x18) = *(u32*)(self + SrcBase + 0x18);
    *(f32*)(self + DstBase + 0x10) = m1;
    *(f32*)(self + DstBase + 0x14) = m2;
}

// --- REP[42]: 2x 101B = 202B Weapon_SmoothstepFrac ---
template <u32 DurOff, u32 EndOff>
static __forceinline f32 Weapon_SmoothstepFrac_Impl_B7P(const u8* wpn, f32 curTime)
{
    f32 dur = *(const f32*)(wpn + DurOff);
    if (!(dur > 0.0f))
        return 1.0f;
    f32 t = (curTime - (*(const f32*)(wpn + EndOff) - dur)) / dur;
    if (t < 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    return (3.0f - (t + t)) * (t * t);
}

// --- REP[44]: 2x 90B = 180B Weapon_GetNextAttackDelay ---
template <u32 Off18a4, u32 Off27e0, u32 Off19f1, u32 Off2a4c, u32 Off1310, u32 Off1308, u32 Off130c>
static __forceinline f32 Weapon_GetNextAttackDelay_Impl_B7P(const u8* wpn)
{
    f32 curTime = g_pGlobals_B7P->m_flCurTime;
    if ((*(const s32*)(wpn + Off18a4) > 0 || (*(const s32*)(wpn + Off27e0) == 0 && wpn[Off19f1] == 0)) && *(const s32*)(wpn + Off2a4c) > 0)
        curTime = *(const f32*)(wpn + Off1310);
    f32 t1 = *(const f32*)(wpn + Off1308);
    f32 t2 = *(const f32*)(wpn + Off130c);
    f32 mx = (t1 > t2) ? t1 : t2;
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(mx - curTime)));
}

// --- REP[46]: 2x 87B = 174B Weapon_GetClampedChargeFrac ---
template <u32 ChargeOff, u32 SustOff, u32 SustFlagOff>
static __forceinline f32 Weapon_GetClampedChargeFrac_Impl_B7P(u8* wpn)
{
    if (*(f32*)(wpn + ChargeOff) == 0.0f && !(*(f32*)(wpn + SustOff) > 0.0f && wpn[SustFlagOff] != 0))
        return 0.0f;
    f32 f = Weapon_GetRawChargeFrac_B7P(wpn);
    __m128 v = _mm_max_ss(_mm_set_ss(f), _mm_set_ss(0.0f));
    return _mm_cvtss_f32(_mm_min_ss(v, _mm_set_ss(1.0f)));
}

// --- REP[48]: 2x 58B = 116B Weapon_GetEffectiveCurTime ---
template <u32 Off18a4, u32 Off27e0, u32 Off19f1, u32 Off2a4c, u32 Off1310>
static __forceinline f32 Weapon_GetEffectiveCurTime_Impl_B7P(const u8* wpn)
{
    GlobalVars_B7P* gv = g_pGlobals_B7P;
    if ((*(const s32*)(wpn + Off18a4) > 0 || (*(const s32*)(wpn + Off27e0) == 0 && wpn[Off19f1] == 0)) && *(const s32*)(wpn + Off2a4c) > 0)
        return *(const f32*)(wpn + Off1310);
    return gv->m_flCurTime;
}

extern "C" bool Owner_CheckSlot_B7P(void* owner, s32 slot);
extern "C" bool Weapon_CanCancel_B7P(void* wpn);
extern "C" void Weapon_Cancel_B7P(void* wpn, s32 flag);

// --- REP[27]: 2x 154B = 308B Weapon_CheckState ---
template <u32 SlotOff, u32 FlagOff, u32 StateOff, u32 OwnerStateOff, u32 TimeOff, u32 ActOff>
static __forceinline bool Weapon_CheckState_Impl_B7P(u8* wpn, u8* owner)
{
    if (!Owner_CheckSlot_B7P(owner, *(s32*)(wpn + SlotOff)))
        return false;
    if (wpn[FlagOff] != 0)
        return false;
    switch (*(u32*)(wpn + StateOff))
    {
    case 2:
    case 4:
    case 11:
        if (*(s32*)(owner + OwnerStateOff) != 4 && *(f32*)(wpn + TimeOff) > g_pGlobals_B7P->m_flCurTime)
            return true;
        break;
    }
    if (*(s32*)(wpn + ActOff) != 0x21d && Weapon_CanCancel_B7P(wpn))
        Weapon_Cancel_B7P(wpn, 0);
    return true;
}

// @decomp va=0x140a3e670 symbol=Weapon_GetEffectiveCurTime_Cl_140a3e670 status=cleaned name=sub_140a3e670 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetEffectiveCurTime_Cl_140a3e670(const u8* wpn) { return Weapon_GetEffectiveCurTime_Impl_B7P<0x18a4, 0x27e0, 0x19f1, 0x2a4c, 0x1310>(wpn); }
// @decomp va=0x1410038b0 symbol=Weapon_GetEffectiveCurTime_Sv_1410038b0 status=cleaned name=sub_1410038b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Weapon_GetEffectiveCurTime_Sv_1410038b0(const u8* wpn) { return Weapon_GetEffectiveCurTime_Impl_B7P<0x1814, 0x2750, 0x1961, 0x29bc, 0x1200>(wpn); }

// ============================================================================
// Batch 8: Zero-Callee-Save & Low-Push FP Entity Functions (/fp:precise)
// ============================================================================

struct IRndStreamFull_B8P
{
    virtual void SetSeed(s32 seed);
    virtual void v1();
    virtual f32 RandomFloat(f32 lo, f32 hi); // +0x10
    virtual s32 RandomInt(s32 lo, s32 hi);   // +0x18
};

struct GlobalVarsFull_B8P
{
    u8  pad_00[0x10];
    f32 m_flTime10;
    u8  pad_14[0x04];
    f32 m_flTime18;
    u8  pad_1c[0x0c];
    f32 m_flCurTime;
};

struct ClEntSlot_B8P { u8* ent; u32 serial; u32 pad; u64 q1; u64 q2; };
struct SvEntSlot_B8P { u8* ent; u32 serial; u32 pad; u64 q1; u64 q2; u64 q3; u64 q4; };

struct RecoilQuad_B8P { f32 x, y, w, h; };

extern "C" s32 BaseEnt_Interp108_B8P(u8* self, f32 f1, s32 a3, f32 f3);
extern "C" GlobalVarsFull_B8P* g_pGlobalsFull_B8P;
extern "C" IRndStreamFull_B8P g_RndStreamObj_Sv_B8P;
extern "C" IRndStreamFull_B8P* g_pRndStream_Cl_B8P;
extern "C" f32 Weapon_GetChargeFrac_Cl_B8P(void* wpn);
extern "C" ClEntSlot_B8P g_ClEntList_B8P[];
extern "C" SvEntSlot_B8P g_SvEntList_B8P[];
extern "C" void DispatchEffect_Cl_B8P(const char* name, void* data);
extern "C" void DispatchEffect_Sv_B8P(const char* name, void* data, void* filter);



// ============================================================================
// Batch 9: Low-Push FP Entity / Weapon / Projectile Functions (/fp:precise)
// ============================================================================

struct Vec3_B9P { f32 x, y, z; };

struct ITitan411_B9P
{
    VTABLE_PAD_16_W4(t0_) VTABLE_PAD_16_W4(t1_) VTABLE_PAD_16_W4(t2_) VTABLE_PAD_16_W4(t3_)
    VTABLE_PAD_16_W4(t4_) VTABLE_PAD_16_W4(t5_) VTABLE_PAD_16_W4(t6_) VTABLE_PAD_16_W4(t7_)
    VTABLE_PAD_16_W4(t8_)
    virtual u8* GetFieldObj(); // +0x480 (slot 144)
};

struct IEntSpeedSv_B9P
{
    VTABLE_PAD_16_W4(s0_) VTABLE_PAD_16_W4(s1_) VTABLE_PAD_16_W4(s2_) VTABLE_PAD_16_W4(s3_)
    VTABLE_PAD_16_W4(s4_) VTABLE_PAD_16_W4(s5_)
    virtual void s6_0(); virtual void s6_1();
    virtual bool IsTypeB(); // +0x310 (slot 98)
    virtual bool IsTypeC(); // +0x318 (slot 99)
    virtual bool IsTypeA(); // +0x320 (slot 100)
};

struct IEntSpeedCl_B9P
{
    VTABLE_PAD_16_W4(c0_) VTABLE_PAD_16_W4(c1_) VTABLE_PAD_16_W4(c2_) VTABLE_PAD_16_W4(c3_)
    VTABLE_PAD_16_W4(c4_) VTABLE_PAD_16_W4(c5_) VTABLE_PAD_16_W4(c6_) VTABLE_PAD_16_W4(c7_)
    VTABLE_PAD_16_W4(c8_)
    virtual void c9_0(); virtual void c9_1(); virtual void c9_2(); virtual void c9_3();
    virtual void c9_4(); virtual void c9_5(); virtual void c9_6(); virtual void c9_7();
    virtual void c9_8(); virtual void c9_9(); virtual void c9_a(); virtual void c9_b();
    virtual bool IsTypeB(); // +0x4e0 (slot 156)
    virtual bool IsTypeC(); // +0x4e8 (slot 157)
    virtual bool IsTypeA(); // +0x4f0 (slot 158)
};

struct IProjLifetime_Cl_B9P
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual const Vec3_B9P* GetOrigin(); // +0x40 (slot 8)
    virtual const Vec3_B9P* GetAngles(); // +0x48 (slot 9)
};

struct IProjGrav_Cl_B9P
{
    VTABLE_PAD_16_W4(p0_) VTABLE_PAD_16_W4(p1_) VTABLE_PAD_16_W4(p2_) VTABLE_PAD_16_W4(p3_)
    VTABLE_PAD_16_W4(p4_) VTABLE_PAD_16_W4(p5_) VTABLE_PAD_16_W4(p6_) VTABLE_PAD_16_W4(p7_)
    VTABLE_PAD_16_W4(p8_) VTABLE_PAD_16_W4(p9_) VTABLE_PAD_16_W4(pa_) VTABLE_PAD_16_W4(pb_)
    VTABLE_PAD_16_W4(pc_)
    virtual void pd_0(); virtual void pd_1(); virtual void pd_2(); virtual void pd_3();
    virtual void pd_4(); virtual void pd_5(); virtual void pd_6(); virtual void pd_7();
    virtual void pd_8(); virtual void pd_9(); virtual void pd_a(); virtual void pd_b();
    virtual void pd_c(); virtual void pd_d();
    virtual f32 GetGravityScale(); // +0x670 (slot 206)
};

struct IProjGrav_Sv_B9P
{
    VTABLE_PAD_16_W4(q0_) VTABLE_PAD_16_W4(q1_) VTABLE_PAD_16_W4(q2_) VTABLE_PAD_16_W4(q3_)
    VTABLE_PAD_16_W4(q4_) VTABLE_PAD_16_W4(q5_) VTABLE_PAD_16_W4(q6_) VTABLE_PAD_16_W4(q7_)
    VTABLE_PAD_16_W4(q8_)
    virtual void q9_0(); virtual void q9_1(); virtual void q9_2(); virtual void q9_3();
    virtual void q9_4(); virtual void q9_5(); virtual void q9_6(); virtual void q9_7();
    virtual void q9_8(); virtual void q9_9(); virtual void q9_a(); virtual void q9_b();
    virtual void q9_c(); virtual void q9_d(); virtual void q9_e();
    virtual f32 GetGravityScale(); // +0x4f8 (slot 159)
};

struct GlobalVarsTick_B9P
{
    u8  pad_00[0x10];
    f32 m_flTime10;   // +0x10
    u8  pad_14[0x2c];
    s32 m_nTickCount; // +0x40
};

struct ConVar68_B9P
{
    u8  pad_00[0x68];
    f32 m_flVal; // +0x68
};

extern "C" const char* Weapon_GetName_Cl_B9P(u8* wpn);
extern "C" void Ent_CalcAbsOrigin_Sv_B9P(u8* ent);
extern "C" void Ent_CalcAbsVelocity_Sv_B9P(u8* ent);
extern "C" void Ent_CalcAbsVelocity_Cl_B9P(u8* ent);
extern "C" void Vortex_GetBounds_Sv_B9P(u8* self, Vec3_B9P* mins, Vec3_B9P* maxs);
extern "C" void Collision_SetBounds_Sv_B9P(u8* col, Vec3_B9P* mins, Vec3_B9P* maxs);
extern "C" void Ent_SetNextThink_Sv_B9P(u8* self, f32 t, const char* ctx);
extern "C" void Ent_SetNextThink_Cl_B9P(u8* self, f32 t, const char* ctx);
extern "C" GlobalVarsTick_B9P* g_pGlobalsTick_Cl_B9P;
extern "C" GlobalVarsTick_B9P* g_pGlobalsTick_Sv_B9P;
extern "C" void Weapon_AirBurst_Cl_B9P(u8* self, const Vec3_B9P* pos, const Vec3_B9P* ang, s32 idx);
extern "C" void Ent_Release_Cl_B9P(u8* self);
extern "C" void Missile_OnArrive_Cl_B9P(u8* ent);
extern "C" void BaseProj_OnDataChanged_Cl_B9P(u8* self, s32 type);
extern "C" Vec3_B9P g_VecZero_B9P;
extern "C" Vec3_B9P* Proj_CalcCustomVel_Cl_B9P(u8* self, Vec3_B9P* out, f32 f1, f32 f2);
extern "C" Vec3_B9P* Proj_CalcCustomVel_Sv_B9P(u8* self, Vec3_B9P* out, f32 f1, f32 f2);
extern "C" ConVar68_B9P* g_pCVarGravity_B9P;
extern "C" void Ballistic_Step_B9P(const Vec3_B9P* vel, f32 grav, f32 drag, f32 dt, Vec3_B9P* outDelta, Vec3_B9P* outEndVel);
extern "C" void Missile_EvalTargetPos_Cl_B9P(u8* self, Vec3_B9P* out, void* a3, void* a4, f32* pRand);
extern "C" void Missile_EvalTargetPos_Sv_B9P(u8* self, Vec3_B9P* out, void* a3, void* a4, f32* pRand);
extern "C" bool Zipline_HasCurve_Sv_B9P(u8* self);

// @decomp va=0x140a50600 symbol=Weapon_ForceCooldownMilestone_Cl_140a50600 status=cleaned name=sub_140a50600 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ForceCooldownMilestone_Cl_140a50600(u8* self, u32 milestone)
{
    if (self[0x1d5e] == 0)
    {
        ScriptWarn_B7P("ForceCooldownMilestone: Cannot force a cooldown on weapon '%s' that does not overheat.", Weapon_GetName_Cl_B9P(self));
        return;
    }
    if (0.0f >= *(f32*)(self + 0x1d38))
    {
        ScriptWarn_B7P("ForceCooldownMilestone: Cannot force a cooldown on weapon '%s' that does not have cooldown time set.", Weapon_GetName_Cl_B9P(self));
        return;
    }
    if (milestone >= 4u)
    {
        ScriptWarn_B7P("ForceCooldownMilestone: Cooldown milestone %i out of range ( 0 to %i ) on weapon '%s'.", milestone, 4, Weapon_GetName_Cl_B9P(self));
        return;
    }
    *(f32*)(self + 0x1654) = 1.0f;
    *(f32*)(self + 0x165c) = -1.0f;
    *(u32*)(self + 0x1404) = milestone;
}

// @decomp va=0x140a50540 symbol=Weapon_ForceRechamberMilestone_Cl_140a50540 status=cleaned name=sub_140a50540 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ForceRechamberMilestone_Cl_140a50540(u8* self, u32 milestone)
{
    if (self[0x19f1] == 0)
    {
        ScriptWarn_B7P("ForceRechamberMilestone: Cannot force a rechamber on weapon '%s' that is not semi-auto.", Weapon_GetName_Cl_B9P(self));
        return;
    }
    if (0.0f >= *(f32*)(self + 0x1d20))
    {
        ScriptWarn_B7P("ForceRechamberMilestone: Cannot force a rechamber on weapon '%s' that does not have rechamber time.", Weapon_GetName_Cl_B9P(self));
        return;
    }
    if (milestone >= 4u)
    {
        ScriptWarn_B7P("ForceRechamberMilestone: Rechamber milestone %i out of range ( 0 to %i ) on weapon '%s'.", milestone, 4, Weapon_GetName_Cl_B9P(self));
        return;
    }
    self[0x13a6] = 1;
    *(u32*)(self + 0x1400) = milestone;
}

// @decomp va=0x141031410 symbol=CNPC_Titan_vfunc411_141031410 status=cleaned name=CNPC_Titan::vfunc_411 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CNPC_Titan_vfunc411_141031410(ITitan411_B9P* self, const Vec3_B9P* pos)
{
    u8* obj = self->GetFieldObj();
    if (!obj || obj[0xb21] != 0 || !(*(f32*)(obj + 0xb18) > g_pGlobalsTick_Sv_B9P->m_flTime10))
        return 2;
    f32 dx = *(f32*)(obj + 0xb24) - pos->x;
    f32 dy = *(f32*)(obj + 0xb28) - pos->y;
    f32 dz = *(f32*)(obj + 0xb2c) - pos->z;
    f32 r = *(f32*)(obj + 0xb14);
    return (dy * dy + dx * dx + dz * dz) < (r * r);
}

// @decomp va=0x140fd9450 symbol=Ent_GetMaxSpeed_Sv_140fd9450 status=cleaned name=sub_140fd9450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Ent_GetMaxSpeed_Sv_140fd9450(IEntSpeedSv_B9P* self)
{
    if (self->IsTypeA())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xb70))));
    if (self->IsTypeB())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xe70))));
    if (self->IsTypeC())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xb10))));
    return 350.0f;
}

// @decomp va=0x140a14a30 symbol=Ent_GetMaxSpeed_Cl_140a14a30 status=cleaned name=sub_140a14a30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 Ent_GetMaxSpeed_Cl_140a14a30(IEntSpeedCl_B9P* self)
{
    if (self->IsTypeA())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xa00))));
    if (self->IsTypeB())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xd58))));
    if (self->IsTypeC())
        return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.01f), _mm_set_ss(*(f32*)((u8*)self + 0xa00))));
    return 350.0f;
}

