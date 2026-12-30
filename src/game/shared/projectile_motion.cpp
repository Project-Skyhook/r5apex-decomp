// Shared projectile, missile, crossbow bolt, grapple hook, physics object, and particle operator methods.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct CGlobalVars_PM
{
    u8 pad_00[0x10];
    f32 m_flCurTime;            // +0x10
    u8 pad_14[0x2c];
    s32 m_nTickCount;           // +0x40
    f32 m_flTickInterval;       // +0x44
};

struct ConVar_PM
{
    u8 pad_00[0x6c];
    s32 m_nValue;               // +0x6c
};

struct IModelPrecache_PM
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual s32 PrecacheModel(const char* name) = 0; // +0x38
    virtual u8 IsModelPrecached(const char* name) = 0; // +0x40
};

#define VTABLE_PAD_16_PM(p) \
    virtual void p##0() = 0; virtual void p##1() = 0; virtual void p##2() = 0; virtual void p##3() = 0; \
    virtual void p##4() = 0; virtual void p##5() = 0; virtual void p##6() = 0; virtual void p##7() = 0; \
    virtual void p##8() = 0; virtual void p##9() = 0; virtual void p##a() = 0; virtual void p##b() = 0; \
    virtual void p##c() = 0; virtual void p##d() = 0; virtual void p##e() = 0; virtual void p##f() = 0;

struct CMissile_PM
{
    u8 pad_00[0x1f09];
    u8 m_bArmed;                // +0x1f09
    u8 pad_1f0a[0x4ba];
    s32 m_nArmTick;             // +0x23c4
    u8 pad_23c8[0x188];
    f32 m_flFlightTime;         // +0x2550
};

struct CCrossbowBolt_PM
{
    u8 pad_00[0x40];
    u8 m_Networkable[0x2384];   // +0x40
    s32 m_nServerExpireTick;    // +0x23c4
    u8 pad_23c8[0x104];
    s32 m_nClientExpireTick;    // +0x24cc
};

struct CGrappleHook_PM
{
    u8 pad_00[0x328];
    u8 m_Collision[0x28];       // +0x328
    u32 m_nSolidFlags;          // +0x350
};

struct C_PhysicsObject_PM
{
    VTABLE_PAD_16_PM(o0_) VTABLE_PAD_16_PM(o1_) VTABLE_PAD_16_PM(o2_)
    virtual void WorldToLocalVector(Vector* pDst, const Vector* pSrc) = 0; // +0x180 (slot 48)

    u8* m_pBody;                // +0x08
    u8 pad_10[0x20];
    char m_szName[0x40];        // +0x30
};

struct C_PhysicsObjectRaw_PM
{
    void* vtable;               // +0x00
    void* m_pBody;              // +0x08
    u8 pad_10[0x60];
    u8 m_CallbackData[0x18];    // +0x70
    s32 m_nCallbackCount;       // +0x88
};

struct C_OP_WorldTrace_PM
{
    u8 pad_00[0x70];
    s32 m_nCollisionMode;       // +0x70
    u32 pad_74;
    f32 m_flSlideAmount;        // +0x78
    f32 m_flBounceAmount;       // +0x7c
};

struct C_INIT_CreateWithinSphere_PM
{
    u8 pad_00[0x98];
    s32 m_nControlPoint;        // +0x98
    s32 m_nScaleCP;             // +0x9c
    u8 pad_a0[0x0e];
    u8 m_bUseAllCPs;            // +0xae
};

struct C_INIT_RandomAlpha_PM
{
    u8 pad_00[0x78];
    s32 m_nAlphaMin;            // +0x78
    s32 m_nAlphaMax;            // +0x7c
    f32 m_flAlphaMinNorm;       // +0x80
    f32 m_flAlphaMaxNorm;       // +0x84
};

struct C_INIT_CreateFromPlaneCache_PM
{
    u8 pad_00[0x78];
    Vector m_vOffsetMin;        // +0x78
    Vector m_vOffsetMax;        // +0x84
    u8 m_bUseOffset;            // +0x90
};

typedef u32 (*GetCurrentThreadIdFn_PM)();

extern "C" CGlobalVars_PM* g_pServerGlobals_PM_14D4EC368;
extern "C" CGlobalVars_PM* g_pClientGlobals_PM_14171F448;
extern "C" void* g_vtable_PhysicsObject_PM[];
extern "C" Vector g_vecZeroDefault_PM;
extern "C" IModelPrecache_PM* g_pModelPrecache_PM;
extern "C" u8 g_bAllowLatePrecache_PM;
extern "C" ConVar_PM* g_pStrictPrecache_PM;
extern "C" GetCurrentThreadIdFn_PM g_pfnGetCurrentThreadId_PM;
extern "C" u32 g_nMainThreadId_PM;
extern "C" volatile long g_nSeqPathSeedCounter_PM;

extern "C" void CBaseGrenade_Think_PM(CMissile_PM* self);
extern "C" u8 CMissile_CanDetonate_PM(CMissile_PM* self);
extern "C" void CMissile_Detonate_PM(CMissile_PM* self, s32 reason);
extern "C" void CBaseGrenade_AdvanceTime_PM(CMissile_PM* self, f32 dt);
extern "C" void C_CrossbowBolt_DestroyClient_PM(CCrossbowBolt_PM* self);
extern "C" void C_CrossbowBolt_PostThink_PM(CCrossbowBolt_PM* self);
extern "C" void UTIL_Remove_PM(void* networkable);
extern "C" void CCrossbowBolt_PostThink_PM(CCrossbowBolt_PM* self);
extern "C" void PhysicsCallback_Release_PM(void* pData);
extern "C" void OperatorDeleteSized_PM(void* ptr, size_t sz);
extern "C" void CBaseAnimating_Spawn_PM(CGrappleHook_PM* self);
extern "C" void CBaseEntity_SetModel_PM(CGrappleHook_PM* self, const char* pszModel);
extern "C" void CCollisionProperty_SetSolid_PM(void* coll, s32 solidType);
extern "C" void CBaseEntity_SetMoveType_PM(CGrappleHook_PM* self, s32 moveType, s32 moveCollide);
extern "C" void CCollisionProperty_SetSolidFlags_PM(void* coll, u32 flags);
extern "C" void CCollisionProperty_MarkSurroundingBoundsDirty_PM(void* coll);
extern "C" void CCollisionProperty_UpdatePartition_PM(void* coll);
extern "C" void Script_RaiseError_PM(const char* fmt, ...);
extern "C" void ModelPrecache_RegisterIndex_PM(s32 modelIdx);
extern "C" void Crt_Strncpy_PM(char* dst, const char* src, size_t n);
extern "C" void C_INIT_CreateSequentialPath_BaseV5_PM(void* self, void* ctx);

static __forceinline void V_strncpy_PM(char* pDest, const char* pSrc, size_t maxLen)
{
    Crt_Strncpy_PM(pDest, pSrc, maxLen);
    if (maxLen > 0)
        pDest[maxLen - 1] = '\0';
}

#pragma float_control(precise, on)
// @decomp va=0x140fc9d40 symbol=CMissile_ThinkUpdate status=cleaned name=CMissile::vfunc_304 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_ThinkUpdate(CMissile_PM* self)
{
    CBaseGrenade_Think_PM(self);
    s32 armTick = self->m_nArmTick;
    if ((armTick > 0 && g_pServerGlobals_PM_14D4EC368->m_flCurTime >= (f32)armTick * g_pServerGlobals_PM_14D4EC368->m_flTickInterval) ||
        CMissile_CanDetonate_PM(self))
    {
        if (self->m_bArmed)
            CMissile_Detonate_PM(self, 0);
    }
}

// @decomp va=0x140fc9230 symbol=CMissile_AdvanceFlightTime status=cleaned name=CMissile::vfunc_303 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CMissile_AdvanceFlightTime(CMissile_PM* self, f32 dt)
{
    CBaseGrenade_AdvanceTime_PM(self, dt);
    self->m_flFlightTime += dt;
}

// @decomp va=0x140aaa0c0 symbol=C_OP_WorldTraceConstraint_IsActive status=cleaned name=C_OP_WorldTraceConstraint::vfunc_32 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8 C_OP_WorldTraceConstraint_IsActive(C_OP_WorldTrace_PM* self)
{
    if (self->m_nCollisionMode == 0 || self->m_flSlideAmount != 0.0f || self->m_flBounceAmount != 0.0f)
        return 1;
    return 0;
}

// @decomp va=0x140ab5560 symbol=C_INIT_RandomAlpha_InitializeParams status=cleaned name=C_INIT_RandomAlpha::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomAlpha_InitializeParams(C_INIT_RandomAlpha_PM* self)
{
    self->m_flAlphaMinNorm = (f32)self->m_nAlphaMin / 255.0f;
    self->m_flAlphaMaxNorm = (f32)self->m_nAlphaMax / 255.0f;
}

// @decomp va=0x140abe730 symbol=C_INIT_CreateFromPlaneCache_InitializeParams status=cleaned name=C_INIT_CreateFromPlaneCache::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_CreateFromPlaneCache_InitializeParams(C_INIT_CreateFromPlaneCache_PM* self)
{
    if ((g_vecZeroDefault_PM.x == self->m_vOffsetMin.x &&
        g_vecZeroDefault_PM.y == self->m_vOffsetMin.y &&
        g_vecZeroDefault_PM.z == self->m_vOffsetMin.z) ||
        (g_vecZeroDefault_PM.x == self->m_vOffsetMax.x &&
        g_vecZeroDefault_PM.y == self->m_vOffsetMax.y &&
        g_vecZeroDefault_PM.z == self->m_vOffsetMax.z))
        self->m_bUseOffset = 0;
    else
        self->m_bUseOffset = 1;
}
#pragma float_control(precise, off)

// @decomp va=0x1409ff440 symbol=C_CrossbowBolt_CheckExpire status=cleaned name=C_CrossbowBolt::vfunc_261 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_CrossbowBolt_CheckExpire(CCrossbowBolt_PM* self)
{
    s32 tick = self->m_nClientExpireTick;
    if (tick > 0 && g_pClientGlobals_PM_14171F448->m_nTickCount >= tick)
        C_CrossbowBolt_DestroyClient_PM(self);
    C_CrossbowBolt_PostThink_PM(self);
}

// @decomp va=0x140fc4080 symbol=CCrossbowBolt_CheckExpire status=cleaned name=CCrossbowBolt::vfunc_305 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CCrossbowBolt_CheckExpire(CCrossbowBolt_PM* self)
{
    s32 tick = self->m_nServerExpireTick;
    if (tick > 0 && g_pServerGlobals_PM_14D4EC368->m_nTickCount >= tick)
        UTIL_Remove_PM(self->m_Networkable);
    CCrossbowBolt_PostThink_PM(self);
}

// @decomp va=0x140a8a030 symbol=C_PhysicsObject_ScalarDeletingDtor status=cleaned name=C_PhysicsObject::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE C_PhysicsObjectRaw_PM* C_PhysicsObject_ScalarDeletingDtor(C_PhysicsObjectRaw_PM* self, u32 flags)
{
    self->m_nCallbackCount = 0;
    PhysicsCallback_Release_PM(self->m_CallbackData);
    PhysicsCallback_Release_PM(self->m_CallbackData);
    self->vtable = g_vtable_PhysicsObject_PM;
    if (flags & 1)
        OperatorDeleteSized_PM(self, 0xa0);
    return self;
}

// @decomp va=0x140a6f9c0 symbol=C_PhysicsObject_SetName status=cleaned name=C_PhysicsObject::vfunc_15 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_SetName(C_PhysicsObject_PM* self, const char* pszName)
{
    V_strncpy_PM(self->m_szName, pszName, 0x40);
}

// @decomp va=0x140a89480 symbol=C_PhysicsObject_GetVelocity status=cleaned name=C_PhysicsObject::vfunc_41 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_GetVelocity(C_PhysicsObject_PM* self, Vector* pLinVel, Vector* pAngVel)
{
    u8* body = self->m_pBody;
    if (pLinVel)
    {
        pLinVel->x = *(f32*)(body + 0x1b0);
        pLinVel->y = *(f32*)(body + 0x1b4);
        pLinVel->z = *(f32*)(body + 0x1b8);
    }
    if (pAngVel)
    {
        pAngVel->x = *(f32*)(body + 0x1c0);
        pAngVel->y = *(f32*)(body + 0x1c4);
        pAngVel->z = *(f32*)(body + 0x1c8);
        self->WorldToLocalVector(pAngVel, pAngVel);
        pAngVel->x *= 57.295776f;
        pAngVel->y *= 57.295776f;
        pAngVel->z *= 57.295776f;
    }
}

// @decomp va=0x140ab1b30 symbol=C_INIT_CreateWithinSphere_GetControlPointMask status=cleaned name=C_INIT_CreateWithinSphere::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_CreateWithinSphere_GetControlPointMask(C_INIT_CreateWithinSphere_PM* self)
{
    u64 bit = 1ull << self->m_nControlPoint;
    u64 mask = bit;
    if (self->m_nScaleCP != -1)
        mask |= 1ull << self->m_nScaleCP;
    if (!self->m_bUseAllCPs)
        return mask;
    return ~((1ull << self->m_nControlPoint) - 1ull);
}

// @decomp va=0x140aba8b0 symbol=C_INIT_CreateSequentialPath_InitSeed status=cleaned name=C_INIT_CreateSequentialPath::vfunc_27 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_CreateSequentialPath_InitSeed(void* self, u8* ctx)
{
    C_INIT_CreateSequentialPath_BaseV5_PM(self, ctx);
    u32 val = (u32)_InterlockedIncrement(&g_nSeqPathSeedCounter_PM);
    *(u32*)(ctx + 0x704) = (val * 0x9e3779b9u) >> 20;
}

// @decomp va=0x140f9e860 symbol=CGrappleHook_Spawn status=cleaned name=CGrappleHook::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CGrappleHook_Spawn(CGrappleHook_PM* self)
{
    CBaseAnimating_Spawn_PM(self);
    CBaseEntity_SetModel_PM(self, "mdl/weapons/projectiles/projectile_grapple_hook_anchor_bolt.rmdl");
    CCollisionProperty_SetSolid_PM(self->m_Collision, 0);
    CBaseEntity_SetMoveType_PM(self, 0, 0);
    CCollisionProperty_SetSolidFlags_PM(self->m_Collision, self->m_nSolidFlags | 0x4000u);
    CCollisionProperty_MarkSurroundingBoundsDirty_PM(self->m_Collision);
    CCollisionProperty_UpdatePartition_PM(self->m_Collision);
}

// @decomp va=0x140f9e8e0 symbol=CGrappleHook_Precache status=cleaned name=CGrappleHook::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CGrappleHook_Precache()
{
    const char* pszModel = "mdl/weapons/projectiles/projectile_grapple_hook_anchor_bolt.rmdl";
    if (!g_pModelPrecache_PM->IsModelPrecached(pszModel))
    {
        if (!g_bAllowLatePrecache_PM && g_pStrictPrecache_PM->m_nValue != 0)
        {
            Script_RaiseError_PM(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                pszModel,
                "PrecacheModel",
                pszModel);
        }
        if (g_pfnGetCurrentThreadId_PM() != g_nMainThreadId_PM)
            return;
    }
    s32 idx = g_pModelPrecache_PM->PrecacheModel(pszModel);
    if (idx != -1)
        ModelPrecache_RegisterIndex_PM(idx);
}
