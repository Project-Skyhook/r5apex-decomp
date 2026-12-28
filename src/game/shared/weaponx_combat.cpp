// Shared weapon combat, menu settings, particle operator factories, and physics geometry utilities.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CTriangleEdges
{
    f32 v0[3];                  // +0x00
    f32 pad_0c;
    f32 v1[3];                  // +0x10
    f32 pad_1c;
    f32 v2[3];                  // +0x20
    f32 pad_2c;
    f32 pad_30;
    f32 pad_34;
    f32 e0[3];                  // +0x38
    f32 pad_44;
    f32 e1[3];                  // +0x48
    f32 pad_54;
    f32 e2[3];                  // +0x58
};

struct C_WeaponX_Combat
{
    u8 pad_00[0xac];
    u32 m_nFieldAC;             // +0xac
    u8 pad_b0[0x964];
    u8 m_bFieldA14;             // +0xa14
    u8 m_bFieldA15;             // +0xa15
    u8 m_bFieldA16;             // +0xa16
    u8 pad_a17[0x4dd];
    u32 m_nFieldEF4;            // +0xef4
    u8 pad_ef8[0x1c];
    u32 m_nFieldF14;            // +0xf14
    u8 pad_f18[0x104];
    u32 m_nPrevAC;              // +0x101c
    u8 pad_1020[0x08];
    u8 m_bPrevA16;              // +0x1028
    u8 pad_1029[0x13];
    u32 m_nPrevEF4;             // +0x103c
    u32 m_nPrevF14;             // +0x1040
    u8 pad_1044[0x3c0];
    s32 m_nZoomLevel;           // +0x1404
    u8 pad_1408[0x30];
    s32 m_nEffectSlot;          // +0x1438
    u8 pad_143c[0x204];
    u32 m_nField1640;           // +0x1640
    u8 pad_1644[0x10];
    f32 m_flZoomFrac;           // +0x1654
    u8 pad_1658[0x1c];
    u32 m_nField1674;           // +0x1674
    u8 pad_1678[0x6e6];
    u8 m_bZooming;              // +0x1d5e
    u8 pad_1d5f[0xd31];
    u32 m_nPrev1674;            // +0x2a90
    u32 m_nPrev1640;            // +0x2a94
    u8 pad_2a98[0x3958];
    void* m_pEffectHandle;      // +0x63f0
};

struct CWeaponX_Server_Combat
{
    u8 pad_00[0x1258];
    void* m_pNetVarProxy;       // +0x1258
    u8 pad_1260[0x9c];
    f32 m_flNetFloat;           // +0x12fc
    u8 pad_1300[0x20];
    s32 m_nAmmoSlotIndex;       // +0x1320
    s32 m_nModIndex;            // +0x1324
    u8 pad_1328[0x280];
    u8* m_pWeaponInfo;          // +0x15a8
    u8 pad_15b0[0x11c6];
    u16 m_uExtraFlags;          // +0x2776
    u8 pad_2778[0x1bc];
    s32 m_nAmmoTypes[4];        // +0x2934
    s32 m_nDefaultAmmoType;     // +0x2944
};

struct KeyValues_Menu
{
    u8 pad_00[0x08];
    const char* m_sValue;       // +0x08
    const wchar_t* m_wsValue;   // +0x10
    union
    {
        s32 m_iValue;
        f32 m_flValue;
    };                          // +0x18
    u8 pad_1c[0x0c];
    s8 m_iDataType;             // +0x28
};

struct ScriptMenu_Combat
{
    u8 pad_00[0x3c0];
    u8 m_bModal;                // +0x3c0
    u8 m_bDisableDpad;          // +0x3c1
    u8 m_bDeathScreen;          // +0x3c2
};

struct C_INIT_SequenceFromCP_Combat
{
    u8 pad_00[0x80];
    Vector m_vScale;            // +0x80
};

struct C_INIT_CreateSequentialPath_Combat
{
    u8 pad_00[0x78];
    s32 m_nStartCP;             // +0x78
    s32 m_nEndCP;               // +0x7c
    u8 pad_80[0x16];
    u8 m_bInclusiveRange;       // +0x96
};

struct IParticleSystemQuery_Combat
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual s32 GetCollisionGroupFromName(const char* name) = 0; // +0xa0
};

struct CParticleSystemMgr_Combat
{
    u8 pad_00[0x1a0];
    IParticleSystemQuery_Combat* m_pQuery; // +0x1a0
};

struct C_INIT_LifespanFromVelocity_Combat
{
    u8 pad_00[0x90];
    s32 m_nCollisionGroupNumber; // +0x90
    s32 m_nMaxPlanes;            // +0x94
    s32 m_nClampedPlanes;        // +0x98
    char m_szCollisionGroup[128];// +0x9c
    s32 m_nTraceMask;            // +0x11c
    u8 m_bIncludeWater;          // +0x120
};

struct IMemAlloc_Combat
{
    virtual void v00() = 0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
};

struct CParticleOpInstance
{
    void* vtable;               // +0x00
    u8 pad_08[0x50];
    void* m_pDef;               // +0x58
    Vector4D m_Params;          // +0x60
};

struct IEffectReleaser
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void Release() = 0; // +0x10
};

struct INetVarOwnerProxy
{
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x00
};

struct C_WeaponSwingFloats_Client
{
    u8 pad_00[0x2894];
    f32 m_flDst0;               // +0x2894
    f32 m_flDst1;               // +0x2898
    f32 m_flDst2;               // +0x289c
    f32 m_flDst3;               // +0x28a0
    f32 m_flDst4;               // +0x28a4
    f32 m_flDst5;               // +0x28a8
    f32 m_flDst6;               // +0x28ac
};

struct C_RayGeom_Combat
{
    void* vtable;               // +0x00
    u8 pad_08[0x08];
    s32 type;                   // +0x10
    u8 pad_14[0x2e94];
    u32 m_nField2EA8;           // +0x2ea8
    f32 m_flField2EAC;          // +0x2eac
    u64 m_qField2EB0;           // +0x2eb0
    u64 m_qField2EB8;           // +0x2eb8
    u32 m_nField2EC0;           // +0x2ec0
    u32 pad_2ec4;
    u64 m_qField2EC8;           // +0x2ec8
    u32 m_nField2ED0;           // +0x2ed0
    u32 pad_2ed4;
    u64 m_qField2ED8;           // +0x2ed8
    u32 m_nField2EE0;           // +0x2ee0
};

extern "C" u8 g_bWeaponEffectReleaseEnabled;
extern "C" Vector g_vecSequenceFromCPDefault;
extern "C" CParticleSystemMgr_Combat* g_pParticleSystemMgrCombat;
extern "C" IMemAlloc_Combat* g_pMemAllocCombat;
extern "C" void* g_vtable_ParticleOp_0[];
extern "C" void* g_vtable_ParticleOp_1[];
extern "C" void* g_vtable_ParticleOp_2[];
extern "C" void* g_vtable_ParticleOp_3[];
extern "C" void* g_vtable_ParticleOp_4[];
extern "C" void* g_vtable_ParticleOp_5[];
extern "C" void* g_vtable_RayGeom[];

extern "C" void BasePanel_ApplySettings(void* self, KeyValues_Menu* inResourceData);
extern "C" KeyValues_Menu* KeyValues_FindKey(KeyValues_Menu* kv, const char* keyName, bool bCreate);
extern "C" s32 Crt_Atoi(const char* s);
extern "C" s32 Crt_Wtoi(const wchar_t* s);
extern "C" IMemAlloc_Combat* CreateGlobalMemAlloc();
extern "C" void C_WeaponSwing_InitBaseClient(void* self);
extern "C" void C_WeaponX_BasePreDataUpdate(C_WeaponX_Combat* self);
extern "C" void dxGeom_InitBase(C_RayGeom_Combat* self, void* space, s32 isPlaceable);
extern "C" void RayTriangle_TestInternal(
    void* ctx,
    f32 px, f32 py, f32 pz,
    f32 dx, f32 dy, f32 dz,
    f32 tMin,
    void* outHit,
    f32 extra0,
    f32 extra1);

// @decomp va=0x140a70500 symbol=computeEdges status=cleaned name=computeEdges subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void computeEdges(CTriangleEdges* tri)
{
    tri->e0[0] = tri->v1[0] - tri->v0[0];
    tri->e0[1] = tri->v1[1] - tri->v0[1];
    tri->e0[2] = tri->v1[2] - tri->v0[2];
    tri->e1[0] = tri->v2[0] - tri->v1[0];
    tri->e1[1] = tri->v2[1] - tri->v1[1];
    tri->e1[2] = tri->v2[2] - tri->v1[2];
    tri->e2[0] = tri->v0[0] - tri->v2[0];
    tri->e2[1] = tri->v0[1] - tri->v2[1];
    tri->e2[2] = tri->v0[2] - tri->v2[2];
}

static FORCEINLINE s32 KeyValues_ReadIntInline(KeyValues_Menu* kv, const char* keyName)
{
    KeyValues_Menu* dat = KeyValues_FindKey(kv, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return Crt_Atoi(dat->m_sValue);
        case 5:
            return Crt_Wtoi(dat->m_wsValue);
        case 3:
            return (s32)dat->m_flValue;
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return 0;
}

// @decomp va=0x140a241a0 symbol=ScriptMenu_ApplySettings status=cleaned name=ScriptMenu::ApplySettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptMenu_ApplySettings(ScriptMenu_Combat* self, KeyValues_Menu* inResourceData)
{
    BasePanel_ApplySettings(self, inResourceData);
    self->m_bModal = KeyValues_ReadIntInline(inResourceData, "modal") != 0;
    self->m_bDisableDpad = KeyValues_ReadIntInline(inResourceData, "disableDpad") != 0;
    self->m_bDeathScreen = KeyValues_ReadIntInline(inResourceData, "deathScreen") != 0;
}

#pragma float_control(precise, on)
// @decomp va=0x140a505d0 symbol=C_WeaponX_GetFullZoomLevel status=cleaned name=C_WeaponX::GetFullZoomLevel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 C_WeaponX_GetFullZoomLevel(C_WeaponX_Combat* self)
{
    if (self->m_bZooming && self->m_flZoomFrac == 1.0f)
        return self->m_nZoomLevel;
    return -1;
}
#pragma float_control(precise, off)

// @decomp va=0x140a3d500 symbol=C_WeaponX_ReleaseEffectHandle status=cleaned name=C_WeaponX::ReleaseEffectHandle subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_ReleaseEffectHandle(C_WeaponX_Combat* self)
{
    if (g_bWeaponEffectReleaseEnabled)
    {
        self->m_nEffectSlot = -1;
        u8* handle = (u8*)self->m_pEffectHandle;
        if (handle)
        {
            IEffectReleaser* releaser = (IEffectReleaser*)(handle + 0x18);
            releaser->Release();
        }
        self->m_pEffectHandle = NULL;
    }
    else
    {
        self->m_nEffectSlot = -1;
        self->m_pEffectHandle = NULL;
    }
}

#pragma float_control(precise, on)
// @decomp va=0x141020650 symbol=CWeaponX_SetNetFloat status=cleaned name=CWeaponX::SetNetFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_SetNetFloat(CWeaponX_Server_Combat* self, f32 val)
{
    f32* pVar = &self->m_flNetFloat;
    if (*pVar != val)
    {
        INetVarOwnerProxy* owner = (INetVarOwnerProxy*)((u8*)pVar - 0xa4);
        owner->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140ff8b50 symbol=CWeaponX_GetPrimaryAmmoType status=cleaned name=CWeaponX::vfunc_138 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CWeaponX_GetPrimaryAmmoType(CWeaponX_Server_Combat* self)
{
    s32 modIdx = self->m_nModIndex;
    if ((modIdx >= 0 && self->m_pWeaponInfo[((s64)modIdx << 8) + 0x578a4] != 0) || self->m_uExtraFlags != 0)
        return self->m_nAmmoTypes[self->m_nAmmoSlotIndex];
    return self->m_nDefaultAmmoType;
}

// @decomp va=0x140ab71c0 symbol=C_INIT_SequenceFromCP_GetWrittenAttributes status=cleaned name=C_INIT_SequenceFromCP::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 C_INIT_SequenceFromCP_GetWrittenAttributes(C_INIT_SequenceFromCP_Combat* self)
{
    if (g_vecSequenceFromCPDefault.x == self->m_vScale.x &&
        g_vecSequenceFromCPDefault.y == self->m_vScale.y &&
        g_vecSequenceFromCPDefault.z == self->m_vScale.z)
    {
        return 0;
    }
    return 12;
}
#pragma float_control(precise, off)

// @decomp va=0x140aba7a0 symbol=C_INIT_CreateSequentialPath_GetControlPointMask status=cleaned name=C_INIT_CreateSequentialPath::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_CreateSequentialPath_GetControlPointMask(C_INIT_CreateSequentialPath_Combat* self)
{
    s32 endCP = self->m_nEndCP;
    s32 startCP = self->m_nStartCP;
    if (self->m_bInclusiveRange)
    {
        u64 hi = (1ull << (endCP + 1)) - 1ull;
        u64 lo = ~((1ull << startCP) - 1ull);
        return hi & lo;
    }
    return (1ull << endCP) | (1ull << startCP);
}

// @decomp va=0x140a8f1e0 symbol=dxRay_Ctor status=cleaned name=dxRay::dxRay subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE C_RayGeom_Combat* dxRay_Ctor(C_RayGeom_Combat* self, void* space)
{
    dxGeom_InitBase(self, space, 1);
    self->type = 4;
    self->vtable = g_vtable_RayGeom;
    self->m_nField2EA8 = 0;
    self->m_nField2EC0 = 0;
    self->m_nField2ED0 = 0;
    self->m_nField2EE0 = 0;
    self->m_qField2EB0 = 0;
    self->m_qField2EB8 = 0;
    self->m_qField2EC8 = 0;
    self->m_qField2ED8 = 0;
    self->m_flField2EAC = 1.0f;
    return self;
}

// @decomp va=0x140a5bb80 symbol=C_WeaponX_PreDataUpdate status=cleaned name=C_WeaponX::vfunc_8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponX_PreDataUpdate(C_WeaponX_Combat* self)
{
    self->m_nPrevAC = self->m_nFieldAC;
    self->m_nPrevF14 = self->m_nFieldF14;
    self->m_nPrevEF4 = self->m_nFieldEF4;
    self->m_bPrevA16 = self->m_bFieldA16;
    self->m_bFieldA15 = self->m_bFieldA14;
    C_WeaponX_BasePreDataUpdate(self);
    self->m_nPrev1674 = self->m_nField1674;
    self->m_nPrev1640 = self->m_nField1640;
}

// @decomp va=0x140a06a70 symbol=C_WeaponSwing_SetParamsClient status=cleaned name=C_WeaponSwing::SetParamsClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_WeaponSwing_SetParamsClient(
    C_WeaponSwingFloats_Client* self,
    f32 a2,
    f32 a3,
    f32 p0,
    f32 p1,
    f32 p2,
    f32 p3,
    f32 p4,
    f32 p5,
    f32 p6)
{
    (void)a2;
    (void)a3;
    C_WeaponSwing_InitBaseClient(self);
    self->m_flDst0 = p0;
    self->m_flDst1 = p1;
    self->m_flDst2 = p2;
    self->m_flDst3 = p3;
    self->m_flDst4 = p4;
    self->m_flDst5 = p5;
    self->m_flDst6 = p6;
}

// @decomp va=0x140abd5c0 symbol=C_INIT_LifespanFromVelocity_InitializeParams status=cleaned name=C_INIT_LifespanFromVelocity::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_LifespanFromVelocity_InitializeParams(C_INIT_LifespanFromVelocity_Combat* self)
{
    self->m_nCollisionGroupNumber =
        g_pParticleSystemMgrCombat->m_pQuery->GetCollisionGroupFromName(self->m_szCollisionGroup);
    s32 maxPlanes = self->m_nMaxPlanes;
    if (maxPlanes > 41)
        maxPlanes = 41;
    self->m_nClampedPlanes = maxPlanes - 1;
    self->m_nTraceMask = !self->m_bIncludeWater ? 0x640400b : 0x640403b;
}

// @decomp va=0x140a70b20 symbol=RayTriangle_TestVectors status=cleaned name=RayTriangle_TestVectors subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RayTriangle_TestVectors(
    void* ctx,
    const Vector* origin,
    const Vector* dir,
    f32 tMin,
    void* outHit,
    f32 extra0,
    f32 extra1)
{
    RayTriangle_TestInternal(
        ctx,
        origin->x, origin->y, origin->z,
        dir->x, dir->y, dir->z,
        tMin,
        outHit,
        extra0,
        extra1);
}

static FORCEINLINE CParticleOpInstance* ParticleOpDef_CreateInstanceCommon(
    void* def,
    const Vector4D* params,
    size_t allocSize,
    void* vtable)
{
    IMemAlloc_Combat* alloc = g_pMemAllocCombat;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAllocCombat = alloc;
    }
    u8* raw = (u8*)alloc->Alloc(allocSize);
    uintptr_t p = (uintptr_t)raw;
    if (p)
    {
        p = (p + 0x17) & ~(uintptr_t)0x0f;
        ((u8**)p)[-1] = raw;
        ((CParticleOpInstance*)p)->vtable = vtable;
    }
    CParticleOpInstance* inst = (CParticleOpInstance*)p;
    inst->m_pDef = def;
    inst->m_Params = *params;
    return inst;
}

// @decomp va=0x140aac2e0 symbol=CParticleOpDef_Create_0 status=cleaned name=CParticleOperatorDefinition::CreateInstance_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_0(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0x9f, g_vtable_ParticleOp_0);
}

// @decomp va=0x140aac410 symbol=CParticleOpDef_Create_1 status=cleaned name=CParticleOperatorDefinition::CreateInstance_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_1(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0x147, g_vtable_ParticleOp_1);
}

// @decomp va=0x140aac530 symbol=CParticleOpDef_Create_2 status=cleaned name=CParticleOperatorDefinition::CreateInstance_2 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_2(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0x8f, g_vtable_ParticleOp_2);
}

// @decomp va=0x140aac6a0 symbol=CParticleOpDef_Create_3 status=cleaned name=CParticleOperatorDefinition::CreateInstance_3 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_3(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0xa7, g_vtable_ParticleOp_3);
}

// @decomp va=0x140aac7f0 symbol=CParticleOpDef_Create_4 status=cleaned name=CParticleOperatorDefinition::CreateInstance_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_4(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0xaf, g_vtable_ParticleOp_4);
}

// @decomp va=0x140aac950 symbol=CParticleOpDef_Create_5 status=cleaned name=CParticleOperatorDefinition::CreateInstance_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CParticleOpInstance* CParticleOpDef_Create_5(void* def, const Vector4D* params)
{
    return ParticleOpDef_CreateInstanceCommon(def, params, 0xa7, g_vtable_ParticleOp_5);
}
