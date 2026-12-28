// Server-side entity scalar deleting destructors.

#include "tier0/platform.h"

struct IMemAllocSD
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocSD* g_pMemAlloc;
extern "C" IMemAllocSD* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void CBaseEntity_Dtor_SD(void* self);
extern "C" void CBaseAnimating_Dtor_SD(void* self);
extern "C" void CTriggerBase_Dtor_SD(void* self);
extern "C" void CScriptMoverBase_Dtor_SD(void* self);
extern "C" void CNPCBase_Dtor_SD(void* self);
extern "C" void UtlVector_Purge_SD(void* vec);
extern "C" void FreeHelperObj_SD(void* p);
extern "C" void SubDtor_e81700(void* p);
extern "C" void SubDtor_edfd70(void* p);
extern "C" void SubDtor_cd4580(void* p);
extern "C" void UTIL_Remove_SD(void* ent);

FORCEINLINE IMemAllocSD* GetMemAllocSD()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

FORCEINLINE void FreeEntitySD(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocSD()->Free(self);
        else
            operator_delete_sized(self, sz);
    }
}

template <typename T>
struct CUtlVectorSD
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_Size;             // +0x18

    FORCEINLINE void FindAndFastRemove(T elem)
    {
        for (s32 i = 0; i < m_Size; ++i)
        {
            if (m_pMemory[i] == elem)
            {
                if (i != -1 && m_Size > 0)
                {
                    if (i != m_Size - 1)
                        m_pMemory[i] = m_pMemory[m_Size - 1];
                    m_Size--;
                }
                return;
            }
        }
    }

    FORCEINLINE void Purge()
    {
        m_Size = 0;
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!g_pMemAlloc)
                {
                    IMemAllocSD* a = CreateGlobalMemAlloc();
                    void* p = m_pMemory;
                    g_pMemAlloc = a;
                    a->Free(p);
                }
                else
                {
                    g_pMemAlloc->Free(m_pMemory);
                }
                m_pMemory = NULL;
            }
            m_nAllocationCount = 0;
        }
    }

    FORCEINLINE void PurgeMemoryOnly()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAllocSD()->Free(m_pMemory);
                m_pMemory = NULL;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CEntInfoSD
{
    void* m_pEntity;        // +0x00
    u32 m_SerialNumber;     // +0x08
    u8 pad_0c[0x24];
}; // size 0x30

extern "C" CEntInfoSD g_ServerEntInfo[];

// --- CEnvExplosion::vfunc_1 (121B) ---
// @decomp va=0x140d46b50 symbol=CEnvExplosion_ScalarDtor status=matched name=CEnvExplosion::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CEnvExplosion_ScalarDtor(void* self, u32 flags)
{
    *(void**)((u8*)self + 0xb68) = NULL;
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb90);
    return self;
}

// --- CBoneFollower::vfunc_1 (126B) ---
extern "C" s32 g_nBoneFollowerCount;
extern "C" void* g_pVTable_CBoneFollower;

// @decomp va=0x140d7b710 symbol=CBoneFollower_ScalarDtor status=matched name=CBoneFollower::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBoneFollower_ScalarDtor(void* self, u32 flags)
{
    g_nBoneFollowerCount--;
    *(void**)self = &g_pVTable_CBoneFollower;
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb40);
    return self;
}

// --- CBaseCombatCharacter::vfunc_1 (139B) ---
extern "C" void* g_pVTable_CBaseCombatCharacter;

// @decomp va=0x140cd5370 symbol=CBaseCombatCharacter_ScalarDtor status=matched name=CBaseCombatCharacter::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBaseCombatCharacter_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CBaseCombatCharacter;
    SubDtor_cd4580(self);
    *(void**)((u8*)self + 0x5900) = NULL;
    CBaseAnimating_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x5960);
    return self;
}

// --- CEnvShake::vfunc_1 (140B) ---
extern "C" void* g_pVTable_CEnvShake;

// @decomp va=0x140d44a50 symbol=CEnvShake_ScalarDtor status=matched name=CEnvShake::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CEnvShake_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CEnvShake;
    void* obj = *(void**)((u8*)self + 0xb38);
    if (obj)
        FreeHelperObj_SD(obj);
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb60);
    return self;
}

// --- CScriptNetDataGlobal::vfunc_1 (146B) ---
extern "C" void* g_pVTable_CScriptNetDataGlobal;
extern "C" void* g_pScriptNetDataGlobalSingleton;

// @decomp va=0x140c19700 symbol=CScriptNetDataGlobal_ScalarDtor status=matched name=CScriptNetDataGlobal::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CScriptNetDataGlobal_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CScriptNetDataGlobal;
    if (g_pScriptNetDataGlobalSingleton == self)
        g_pScriptNetDataGlobalSingleton = NULL;
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xc20);
    return self;
}

// --- CCascadeLight::vfunc_1 (146B) ---
extern "C" void* g_pVTable_CCascadeLight;
extern "C" void* g_pCascadeLightSingleton;

// @decomp va=0x140d46200 symbol=CCascadeLight_ScalarDtor status=matched name=CCascadeLight::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CCascadeLight_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CCascadeLight;
    if (g_pCascadeLightSingleton == self)
        g_pCascadeLightSingleton = NULL;
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xc50);
    return self;
}

// --- CNPC_Goliath::vfunc_1 (158B) ---
extern "C" void* g_pVTable_CNPC_Goliath_A;
extern "C" void* g_pVTable_CNPC_Goliath_B;

// @decomp va=0x140d85a50 symbol=CNPC_Goliath_ScalarDtor status=matched name=CNPC_Goliath::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CNPC_Goliath_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* sub = p + 0x6878;
    *(void**)(sub + 0x00) = &g_pVTable_CNPC_Goliath_A;
    *(void**)(sub + 0x10) = &g_pVTable_CNPC_Goliath_B;
    SubDtor_e81700(sub);
    SubDtor_edfd70(p + 0x6790);
    CNPCBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x69d0);
    return self;
}

// --- CNPC_MeleeOnly::vfunc_1 (158B) ---
extern "C" void* g_pVTable_CNPC_MeleeOnly_A;
extern "C" void* g_pVTable_CNPC_MeleeOnly_B;

// @decomp va=0x140d85c70 symbol=CNPC_MeleeOnly_ScalarDtor status=matched name=CNPC_MeleeOnly::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CNPC_MeleeOnly_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* sub = p + 0x6878;
    *(void**)(sub + 0x00) = &g_pVTable_CNPC_MeleeOnly_A;
    *(void**)(sub + 0x10) = &g_pVTable_CNPC_MeleeOnly_B;
    SubDtor_e81700(sub);
    SubDtor_edfd70(p + 0x6790);
    CNPCBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x69b0);
    return self;
}

// --- ScriptMoverLightweight::vfunc_1 (175B) ---
extern "C" void* g_pVTable_ScriptMoverLW_0;
extern "C" void* g_pVTable_ScriptMoverLW_1;
extern "C" void* g_pVTable_ScriptMoverLW_2;

// @decomp va=0x140c1f090 symbol=ScriptMoverLightweight_ScalarDtor status=matched name=ScriptMoverLightweight::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ScriptMoverLightweight_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_ScriptMoverLW_0;
    *(void**)(p + 0x11f0) = &g_pVTable_ScriptMoverLW_1;
    *(void**)(p + 0x13b0) = &g_pVTable_ScriptMoverLW_2;
    FreeHelperObj_SD(*(void**)(p + 0x13b8));
    UtlVector_Purge_SD(p + 0x14b0);
    CScriptMoverBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x1620);
    return self;
}

// --- CScriptMover::vfunc_1 (175B) ---
extern "C" void* g_pVTable_CScriptMover_0;
extern "C" void* g_pVTable_CScriptMover_1;
extern "C" void* g_pVTable_CScriptMover_2;

// @decomp va=0x140c21c40 symbol=CScriptMover_ScalarDtor status=matched name=CScriptMover::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CScriptMover_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_CScriptMover_0;
    *(void**)(p + 0x11f0) = &g_pVTable_CScriptMover_1;
    *(void**)(p + 0x13b0) = &g_pVTable_CScriptMover_2;
    FreeHelperObj_SD(*(void**)(p + 0x13b8));
    UtlVector_Purge_SD(p + 0x14b0);
    CScriptMoverBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x15e0);
    return self;
}

// --- DoorMover::vfunc_1 (175B) ---
extern "C" void* g_pVTable_DoorMover_0;
extern "C" void* g_pVTable_DoorMover_1;
extern "C" void* g_pVTable_DoorMover_2;

// @decomp va=0x140c81fe0 symbol=DoorMover_ScalarDtor status=matched name=DoorMover::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DoorMover_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_DoorMover_0;
    *(void**)(p + 0x11f0) = &g_pVTable_DoorMover_1;
    *(void**)(p + 0x13b0) = &g_pVTable_DoorMover_2;
    FreeHelperObj_SD(*(void**)(p + 0x13b8));
    UtlVector_Purge_SD(p + 0x14b0);
    CScriptMoverBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x15f0);
    return self;
}

// --- CMovieDisplay::vfunc_1 (179B) ---
extern "C" void* g_pVTable_CMovieDisplay;

// --- CPointCamera::vfunc_1 (182B) ---
struct CPointCameraNode
{
    u8 pad_00[0xb20];
    CPointCameraNode* m_pNext; // +0xb20
};

extern "C" void* g_pVTable_CPointCamera;
extern "C" CPointCameraNode* g_pPointCameraListHead;

// @decomp va=0x140de9800 symbol=CPointCamera_ScalarDtor status=matched name=CPointCamera::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPointCamera_ScalarDtor(CPointCameraNode* self, u32 flags)
{
    *(void**)self = &g_pVTable_CPointCamera;
    CPointCameraNode** pp = &g_pPointCameraListHead;
    CPointCameraNode* cur = *pp;
    while (cur)
    {
        if (cur == self)
        {
            *pp = cur->m_pNext;
            break;
        }
        pp = &cur->m_pNext;
        cur = *pp;
    }
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb30);
    return self;
}

// --- CSkyCamera::vfunc_1 (182B) ---
struct CSkyCameraNode
{
    u8 pad_00[0xb88];
    CSkyCameraNode* m_pNext; // +0xb88
};

extern "C" void* g_pVTable_CSkyCamera;
extern "C" CSkyCameraNode* g_pSkyCameraListHead;

// @decomp va=0x140e06480 symbol=CSkyCamera_ScalarDtor status=matched name=CSkyCamera::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CSkyCamera_ScalarDtor(CSkyCameraNode* self, u32 flags)
{
    *(void**)self = &g_pVTable_CSkyCamera;
    CSkyCameraNode** pp = &g_pSkyCameraListHead;
    CSkyCameraNode* cur = *pp;
    while (cur)
    {
        if (cur == self)
        {
            *pp = cur->m_pNext;
            break;
        }
        pp = &cur->m_pNext;
        cur = *pp;
    }
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb90);
    return self;
}

// --- CPhysicsNPCSolver::vfunc_1 (198B) ---
struct CPhysicsNPCSolverNode
{
    void* m_pVTable0;             // +0x00
    u8 pad_08[0xb08];
    void* m_pVTable1;             // +0xb10
    CPhysicsNPCSolverNode* m_pNext; // +0xb18
};

extern "C" void* g_pVTable_CPhysicsNPCSolver_0;
extern "C" void* g_pVTable_CPhysicsNPCSolver_1;
extern "C" CPhysicsNPCSolverNode* g_pNPCSolverListHead;

// @decomp va=0x140d89900 symbol=CPhysicsNPCSolver_ScalarDtor status=matched name=CPhysicsNPCSolver::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPhysicsNPCSolver_ScalarDtor(CPhysicsNPCSolverNode* self, u32 flags)
{
    self->m_pVTable0 = &g_pVTable_CPhysicsNPCSolver_0;
    self->m_pVTable1 = &g_pVTable_CPhysicsNPCSolver_1;
    CPhysicsNPCSolverNode** pp = &g_pNPCSolverListHead;
    CPhysicsNPCSolverNode* cur = *pp;
    while (cur)
    {
        if (cur == self)
        {
            *pp = cur->m_pNext;
            break;
        }
        pp = &cur->m_pNext;
        cur = *pp;
    }
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xb40);
    return self;
}

// --- CPropSurvival::vfunc_1 (210B) ---
extern "C" void* g_pVTable_CPropSurvival;
extern "C" CUtlVectorSD<void*> g_PropSurvivalList;

// @decomp va=0x140c10f60 symbol=CPropSurvival_ScalarDtor status=matched name=CPropSurvival::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPropSurvival_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CPropSurvival;
    g_PropSurvivalList.FindAndFastRemove(self);
    CBaseAnimating_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x1210);
    return self;
}

// --- CPlayerVehicle::vfunc_1 (210B) ---
extern "C" void* g_pVTable_CPlayerVehicle;
extern "C" CUtlVectorSD<void*> g_PlayerVehicleList;

// @decomp va=0x140e3cf90 symbol=CPlayerVehicle_ScalarDtor status=matched name=CPlayerVehicle::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPlayerVehicle_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CPlayerVehicle;
    g_PlayerVehicleList.FindAndFastRemove(self);
    CBaseAnimating_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x1290);
    return self;
}

// --- CTriggerPointGravity::vfunc_1 (222B) ---
extern "C" void* g_pVTable_CTriggerPointGravity;
extern "C" CUtlVectorSD<void*> g_TriggerGravityList;

// @decomp va=0x140e36070 symbol=CTriggerPointGravity_ScalarDtor status=matched name=CTriggerPointGravity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTriggerPointGravity_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CTriggerPointGravity;
    g_TriggerGravityList.FindAndFastRemove(self);
    UtlVector_Purge_SD((u8*)self + 0xce0);
    CTriggerBase_Dtor_SD(self);
    FreeEntitySD(self, flags, 0xd40);
    return self;
}

// --- CTriggerSoundscape::vfunc_1 (288B) ---
struct CTriggerSoundscape
{
    u8 pad_00[0xd78];
    CUtlVectorSD<void*> m_Vec; // +0xd78
};

// --- CPointPlayerMoveConstraint::vfunc_1 (304B) ---
struct CPointPlayerMoveConstraint
{
    u8 pad_00[0xb20];
    CUtlVectorSD<void*> m_Vec; // +0xb20
    u8 pad_b3c[0x04];
    u8 m_Extra[8];             // +0xb40
};

// --- CTriggerHurt::vfunc_1 (312B) ---
struct CTriggerHurtSD
{
    u8 pad_00[0xd00];
    u8 m_Vec0[0x28];           // +0xd00
    u8 m_Vec1[0x28];           // +0xd28
    CUtlVectorSD<void*> m_Vec; // +0xd50
};

// --- CDropPodSpawnPoint::vfunc_1 (335B) ---
struct CSpawnPointSD
{
    void* m_pVTable;        // +0x00
    u8 pad_08[0xb08];
    u8 m_Vec[0x28];         // +0xb10
    u8 m_bFlag;             // +0xb38
};

extern "C" void* g_pVTable_CDropPodSpawnPoint;
extern "C" CUtlVectorSD<void*> g_DropPodSpawnListA;
extern "C" CUtlVectorSD<void*> g_DropPodSpawnListB;

// @decomp va=0x140e192c0 symbol=CDropPodSpawnPoint_ScalarDtor status=matched name=CDropPodSpawnPoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CDropPodSpawnPoint_ScalarDtor(CSpawnPointSD* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CDropPodSpawnPoint;
    if (self->m_bFlag)
        g_DropPodSpawnListA.FindAndFastRemove(self);
    else
        g_DropPodSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge_SD(self->m_Vec);
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x2350);
    return self;
}

// --- CHumanSpawnPoint::vfunc_1 (335B) ---
extern "C" void* g_pVTable_CHumanSpawnPoint;
extern "C" CUtlVectorSD<void*> g_HumanSpawnListA;
extern "C" CUtlVectorSD<void*> g_HumanSpawnListB;

// @decomp va=0x140e198f0 symbol=CHumanSpawnPoint_ScalarDtor status=matched name=CHumanSpawnPoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CHumanSpawnPoint_ScalarDtor(CSpawnPointSD* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CHumanSpawnPoint;
    if (self->m_bFlag)
        g_HumanSpawnListA.FindAndFastRemove(self);
    else
        g_HumanSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge_SD(self->m_Vec);
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x2350);
    return self;
}

// --- CTitanSpawnPoint::vfunc_1 (335B) ---
extern "C" void* g_pVTable_CTitanSpawnPoint;
extern "C" CUtlVectorSD<void*> g_TitanSpawnListA;
extern "C" CUtlVectorSD<void*> g_TitanSpawnListB;

// @decomp va=0x140e19bb0 symbol=CTitanSpawnPoint_ScalarDtor status=matched name=CTitanSpawnPoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTitanSpawnPoint_ScalarDtor(CSpawnPointSD* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CTitanSpawnPoint;
    if (self->m_bFlag)
        g_TitanSpawnListA.FindAndFastRemove(self);
    else
        g_TitanSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge_SD(self->m_Vec);
    CBaseEntity_Dtor_SD(self);
    FreeEntitySD(self, flags, 0x2350);
    return self;
}

// --- CPhysicsProp::vfunc_1 (362B) ---
extern "C" void* g_pVTable_CPhysicsProp_0;
extern "C" void* g_pVTable_CPhysicsProp_1;
extern "C" void* g_pVTable_CPhysicsProp_2;
extern "C" s32 g_nPhysicsPropCount;
extern "C" CUtlVectorSD<void*> g_PhysicsPropList;

struct CPhysicsPropFlags
{
    u32 pad_bits : 22;
    u32 m_bFlag22 : 1;
    u32 rest_bits : 9;
};

// --- CAI_BlendedMotor::vfunc_1 (450B) ---
struct CAI_BlendedMotorSD
{
    u8 pad_00[0x100];
    CUtlVectorSD<void*> m_VecA; // +0x100
    CUtlVectorSD<void*> m_VecB; // +0x120
};

extern "C" void CAI_MotorBase_Dtor(void* self);

// --- CPointTemplate::vfunc_1 (466B) ---
struct CPointTemplateSD
{
    u8 pad_00[0xb90];
    CUtlVectorSD<void*> m_VecA; // +0xb90
    CUtlVectorSD<void*> m_VecB; // +0xbb0
    u8 m_Extra[0x30];           // +0xbd0
};
