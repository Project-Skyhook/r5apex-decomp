// Server-side entity, AI path, and game system scalar deleting destructors.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void EntityDelete_1401b3280(void* ptr, size_t sz);
extern "C" void CBaseEntity_Dtor(void* self);
extern "C" void CBaseAnimating_Dtor(void* self);
extern "C" void CTriggerBase_Dtor(void* self);
extern "C" void CScriptMoverBase_Dtor(void* self);
extern "C" void CNPCBase_Dtor(void* self);
extern "C" void UtlVector_Purge(void* vec);
extern "C" void FreeHelperObj(void* p);
extern "C" void NPCSubObj_Dtor(void* p);
extern "C" void NPCTail_Dtor(void* p);
extern "C" void CombatCharSub_Dtor(void* p);

FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

FORCEINLINE void FreeEntityMemory(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAlloc()->Free(self);
        else
            EntityDelete_1401b3280(self, sz);
    }
}

template <typename T>
struct CUtlVector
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
};

// Scalar deleting destructor for CEnvExplosion (0xB90 bytes).
// @decomp va=0x140d46b50 symbol=CEnvExplosion_ScalarDtor status=cleaned name=CEnvExplosion::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CEnvExplosion_ScalarDtor(void* self, u32 flags)
{
    *(void**)((u8*)self + 0xb68) = NULL;
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb90);
    return self;
}

extern "C" s32 g_nBoneFollowerCount;
extern "C" void* g_pVTable_CBoneFollower;

// Scalar deleting destructor for CBoneFollower (0xB40 bytes): decrements global follower count.
// @decomp va=0x140d7b710 symbol=CBoneFollower_ScalarDtor status=cleaned name=CBoneFollower::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBoneFollower_ScalarDtor(void* self, u32 flags)
{
    g_nBoneFollowerCount--;
    *(void**)self = &g_pVTable_CBoneFollower;
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb40);
    return self;
}

extern "C" void* g_pVTable_CBaseCombatCharacter;

// Scalar deleting destructor for CBaseCombatCharacter (0x5960 bytes).
// @decomp va=0x140cd5370 symbol=CBaseCombatCharacter_ScalarDtor status=cleaned name=CBaseCombatCharacter::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CBaseCombatCharacter_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CBaseCombatCharacter;
    CombatCharSub_Dtor(self);
    *(void**)((u8*)self + 0x5900) = NULL;
    CBaseAnimating_Dtor(self);
    FreeEntityMemory(self, flags, 0x5960);
    return self;
}

extern "C" void* g_pVTable_CEnvShake;

// Scalar deleting destructor for CEnvShake (0xB60 bytes): frees optional helper at +0xB38.
// @decomp va=0x140d44a50 symbol=CEnvShake_ScalarDtor status=cleaned name=CEnvShake::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CEnvShake_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CEnvShake;
    void* obj = *(void**)((u8*)self + 0xb38);
    if (obj)
        FreeHelperObj(obj);
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb60);
    return self;
}

extern "C" void* g_pVTable_CScriptNetDataGlobal;
extern "C" void* g_pScriptNetDataGlobalSingleton;

// Scalar deleting destructor for CScriptNetDataGlobal (0xC20 bytes): clears singleton pointer.
// @decomp va=0x140c19700 symbol=CScriptNetDataGlobal_ScalarDtor status=cleaned name=CScriptNetDataGlobal::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CScriptNetDataGlobal_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CScriptNetDataGlobal;
    if (g_pScriptNetDataGlobalSingleton == self)
        g_pScriptNetDataGlobalSingleton = NULL;
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xc20);
    return self;
}

extern "C" void* g_pVTable_CCascadeLight;
extern "C" void* g_pCascadeLightSingleton;

// Scalar deleting destructor for CCascadeLight (0xC50 bytes): clears singleton pointer.
// @decomp va=0x140d46200 symbol=CCascadeLight_ScalarDtor status=cleaned name=CCascadeLight::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CCascadeLight_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CCascadeLight;
    if (g_pCascadeLightSingleton == self)
        g_pCascadeLightSingleton = NULL;
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xc50);
    return self;
}

extern "C" void* g_pVTable_CNPC_Goliath_A;
extern "C" void* g_pVTable_CNPC_Goliath_B;

// Scalar deleting destructor for CNPC_Goliath (0x69D0 bytes).
// @decomp va=0x140d85a50 symbol=CNPC_Goliath_ScalarDtor status=cleaned name=CNPC_Goliath::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CNPC_Goliath_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* sub = p + 0x6878;
    *(void**)(sub + 0x00) = &g_pVTable_CNPC_Goliath_A;
    *(void**)(sub + 0x10) = &g_pVTable_CNPC_Goliath_B;
    NPCSubObj_Dtor(sub);
    NPCTail_Dtor(p + 0x6790);
    CNPCBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x69d0);
    return self;
}

extern "C" void* g_pVTable_CNPC_MeleeOnly_A;
extern "C" void* g_pVTable_CNPC_MeleeOnly_B;

// Scalar deleting destructor for CNPC_MeleeOnly (0x69B0 bytes).
// @decomp va=0x140d85c70 symbol=CNPC_MeleeOnly_ScalarDtor status=cleaned name=CNPC_MeleeOnly::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CNPC_MeleeOnly_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    u8* sub = p + 0x6878;
    *(void**)(sub + 0x00) = &g_pVTable_CNPC_MeleeOnly_A;
    *(void**)(sub + 0x10) = &g_pVTable_CNPC_MeleeOnly_B;
    NPCSubObj_Dtor(sub);
    NPCTail_Dtor(p + 0x6790);
    CNPCBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x69b0);
    return self;
}

extern "C" void* g_pVTable_ScriptMoverLW_0;
extern "C" void* g_pVTable_ScriptMoverLW_1;
extern "C" void* g_pVTable_ScriptMoverLW_2;

// Scalar deleting destructor for ScriptMoverLightweight (0x1620 bytes).
// @decomp va=0x140c1f090 symbol=ScriptMoverLightweight_ScalarDtor status=cleaned name=ScriptMoverLightweight::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ScriptMoverLightweight_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_ScriptMoverLW_0;
    *(void**)(p + 0x11f0) = &g_pVTable_ScriptMoverLW_1;
    *(void**)(p + 0x13b0) = &g_pVTable_ScriptMoverLW_2;
    FreeHelperObj(*(void**)(p + 0x13b8));
    UtlVector_Purge(p + 0x14b0);
    CScriptMoverBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x1620);
    return self;
}

extern "C" void* g_pVTable_CScriptMover_0;
extern "C" void* g_pVTable_CScriptMover_1;
extern "C" void* g_pVTable_CScriptMover_2;

// Scalar deleting destructor for CScriptMover (0x15E0 bytes).
// @decomp va=0x140c21c40 symbol=CScriptMover_ScalarDtor status=cleaned name=CScriptMover::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CScriptMover_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_CScriptMover_0;
    *(void**)(p + 0x11f0) = &g_pVTable_CScriptMover_1;
    *(void**)(p + 0x13b0) = &g_pVTable_CScriptMover_2;
    FreeHelperObj(*(void**)(p + 0x13b8));
    UtlVector_Purge(p + 0x14b0);
    CScriptMoverBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x15e0);
    return self;
}

extern "C" void* g_pVTable_DoorMover_0;
extern "C" void* g_pVTable_DoorMover_1;
extern "C" void* g_pVTable_DoorMover_2;

// Scalar deleting destructor for DoorMover (0x15F0 bytes).
// @decomp va=0x140c81fe0 symbol=DoorMover_ScalarDtor status=cleaned name=DoorMover::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DoorMover_ScalarDtor(void* self, u32 flags)
{
    u8* p = (u8*)self;
    *(void**)(p + 0x00) = &g_pVTable_DoorMover_0;
    *(void**)(p + 0x11f0) = &g_pVTable_DoorMover_1;
    *(void**)(p + 0x13b0) = &g_pVTable_DoorMover_2;
    FreeHelperObj(*(void**)(p + 0x13b8));
    UtlVector_Purge(p + 0x14b0);
    CScriptMoverBase_Dtor(self);
    FreeEntityMemory(self, flags, 0x15f0);
    return self;
}

struct CPointCameraNode
{
    u8 pad_00[0xb20];
    CPointCameraNode* m_pNext; // +0xb20
};

extern "C" void* g_pVTable_CPointCamera;
extern "C" CPointCameraNode* g_pPointCameraListHead;

// Scalar deleting destructor for CPointCamera (0xB30 bytes): unlinks from global camera list.
// @decomp va=0x140de9800 symbol=CPointCamera_ScalarDtor status=cleaned name=CPointCamera::ScalarDeletingDtor subsys=server_and_world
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
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb30);
    return self;
}

struct CSkyCameraNode
{
    u8 pad_00[0xb88];
    CSkyCameraNode* m_pNext; // +0xb88
};

extern "C" void* g_pVTable_CSkyCamera;
extern "C" CSkyCameraNode* g_pSkyCameraListHead;

// Scalar deleting destructor for CSkyCamera (0xB90 bytes): unlinks from global sky camera list.
// @decomp va=0x140e06480 symbol=CSkyCamera_ScalarDtor status=cleaned name=CSkyCamera::ScalarDeletingDtor subsys=server_and_world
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
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb90);
    return self;
}

struct CPhysicsNPCSolverNode
{
    void* m_pVTable0;               // +0x00
    u8 pad_08[0xb08];
    void* m_pVTable1;               // +0xb10
    CPhysicsNPCSolverNode* m_pNext; // +0xb18
};

extern "C" void* g_pVTable_CPhysicsNPCSolver_0;
extern "C" void* g_pVTable_CPhysicsNPCSolver_1;
extern "C" CPhysicsNPCSolverNode* g_pNPCSolverListHead;

// Scalar deleting destructor for CPhysicsNPCSolver (0xB40 bytes): unlinks from global solver list.
// @decomp va=0x140d89900 symbol=CPhysicsNPCSolver_ScalarDtor status=cleaned name=CPhysicsNPCSolver::ScalarDeletingDtor subsys=server_and_world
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
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0xb40);
    return self;
}

extern "C" void* g_pVTable_CPropSurvival;
extern "C" CUtlVector<void*> g_PropSurvivalList;

// Scalar deleting destructor for CPropSurvival (0x1210 bytes): unregisters from global list.
// @decomp va=0x140c10f60 symbol=CPropSurvival_ScalarDtor status=cleaned name=CPropSurvival::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPropSurvival_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CPropSurvival;
    g_PropSurvivalList.FindAndFastRemove(self);
    CBaseAnimating_Dtor(self);
    FreeEntityMemory(self, flags, 0x1210);
    return self;
}

extern "C" void* g_pVTable_CPlayerVehicle;
extern "C" CUtlVector<void*> g_PlayerVehicleList;

// Scalar deleting destructor for CPlayerVehicle (0x1290 bytes): unregisters from global list.
// @decomp va=0x140e3cf90 symbol=CPlayerVehicle_ScalarDtor status=cleaned name=CPlayerVehicle::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPlayerVehicle_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CPlayerVehicle;
    g_PlayerVehicleList.FindAndFastRemove(self);
    CBaseAnimating_Dtor(self);
    FreeEntityMemory(self, flags, 0x1290);
    return self;
}

extern "C" void* g_pVTable_CTriggerPointGravity;
extern "C" CUtlVector<void*> g_TriggerGravityList;

// Scalar deleting destructor for CTriggerPointGravity (0xD40 bytes).
// @decomp va=0x140e36070 symbol=CTriggerPointGravity_ScalarDtor status=cleaned name=CTriggerPointGravity::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTriggerPointGravity_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = &g_pVTable_CTriggerPointGravity;
    g_TriggerGravityList.FindAndFastRemove(self);
    UtlVector_Purge((u8*)self + 0xce0);
    CTriggerBase_Dtor(self);
    FreeEntityMemory(self, flags, 0xd40);
    return self;
}

struct CSpawnPoint
{
    void* m_pVTable; // +0x00
    u8 pad_08[0xb08];
    u8 m_Vec[0x28];  // +0xb10
    u8 m_bFlag;      // +0xb38
};

extern "C" void* g_pVTable_CDropPodSpawnPoint;
extern "C" CUtlVector<void*> g_DropPodSpawnListA;
extern "C" CUtlVector<void*> g_DropPodSpawnListB;

// Scalar deleting destructor for CDropPodSpawnPoint (0x2350 bytes).
// @decomp va=0x140e192c0 symbol=CDropPodSpawnPoint_ScalarDtor status=cleaned name=CDropPodSpawnPoint::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CDropPodSpawnPoint_ScalarDtor(CSpawnPoint* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CDropPodSpawnPoint;
    if (self->m_bFlag)
        g_DropPodSpawnListA.FindAndFastRemove(self);
    else
        g_DropPodSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge(self->m_Vec);
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0x2350);
    return self;
}

extern "C" void* g_pVTable_CHumanSpawnPoint;
extern "C" CUtlVector<void*> g_HumanSpawnListA;
extern "C" CUtlVector<void*> g_HumanSpawnListB;

// Scalar deleting destructor for CHumanSpawnPoint (0x2350 bytes).
// @decomp va=0x140e198f0 symbol=CHumanSpawnPoint_ScalarDtor status=cleaned name=CHumanSpawnPoint::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CHumanSpawnPoint_ScalarDtor(CSpawnPoint* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CHumanSpawnPoint;
    if (self->m_bFlag)
        g_HumanSpawnListA.FindAndFastRemove(self);
    else
        g_HumanSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge(self->m_Vec);
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0x2350);
    return self;
}

extern "C" void* g_pVTable_CTitanSpawnPoint;
extern "C" CUtlVector<void*> g_TitanSpawnListA;
extern "C" CUtlVector<void*> g_TitanSpawnListB;

// Scalar deleting destructor for CTitanSpawnPoint (0x2350 bytes).
// @decomp va=0x140e19bb0 symbol=CTitanSpawnPoint_ScalarDtor status=cleaned name=CTitanSpawnPoint::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTitanSpawnPoint_ScalarDtor(CSpawnPoint* self, u32 flags)
{
    self->m_pVTable = &g_pVTable_CTitanSpawnPoint;
    if (self->m_bFlag)
        g_TitanSpawnListA.FindAndFastRemove(self);
    else
        g_TitanSpawnListB.FindAndFastRemove(self);
    UtlVector_Purge(self->m_Vec);
    CBaseEntity_Dtor(self);
    FreeEntityMemory(self, flags, 0x2350);
    return self;
}

struct PathNode
{
    u64 m_Pad00;
    PathNode* m_pNext; // +0x08
};

struct PathList
{
    PathNode* m_pTail; // +0x00
    PathNode* m_pHead; // +0x08
};

extern "C" void* g_vft_CAI_Path;
extern "C" void* g_vft_CAI_Path_Base;
extern "C" void LinkedPool_FreeChain(void* p);

// Scalar deleting destructor for CAI_Path (0x108 bytes): returns the node chain at +0x10
// to the pool, deletes both linked lists (+0x28, +0x48), and restores the base vtable.
// @decomp va=0x140c97020 symbol=CAI_Path_ScalarDtor status=cleaned name=CAI_Path::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CAI_Path_ScalarDtor(u8* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path;
    LinkedPool_FreeChain(*reinterpret_cast<void**>(self + 0x10));
    PathList* listA = reinterpret_cast<PathList*>(self + 0x28);
    while (listA->m_pHead)
    {
        PathNode* p = listA->m_pHead;
        listA->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listA->m_pTail = nullptr;
    PathList* listB = reinterpret_cast<PathList*>(self + 0x48);
    while (listB->m_pHead)
    {
        PathNode* p = listB->m_pHead;
        listB->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listB->m_pTail = nullptr;
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path_Base;
    FreeEntityMemory(self, flags, 0x108);
    return self;
}

extern "C" void GameSystem_Unregister_140BBF470(void* self);
extern "C" void* g_vt_IGameSystemPerFrame;
extern "C" void* g_vt_CVScriptServerGameSystem;

// Unregisters from both game system interfaces and optionally frees 0x20 bytes.
// @decomp va=0x140e51a60 symbol=CVScriptServerGameSystem_ScalarDtor status=cleaned name=CVScriptServerGameSystem::ScalarDeletingDtor subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CVScriptServerGameSystem_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_CVScriptServerGameSystem;
    GameSystem_Unregister_140BBF470(self);
    *self = &g_vt_IGameSystemPerFrame;
    GameSystem_Unregister_140BBF470(self);
    if (flags & 1)
        operator_delete_sized(self, 0x20);
    return self;
}
