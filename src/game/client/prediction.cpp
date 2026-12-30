#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client prediction, move helper, and game movement structures
// ---------------------------------------------------------------------------

struct CBaseHandle
{
    union
    {
        u32 m_Value;
        struct
        {
            u16 m_Index;
            u16 m_Serial;
        };
    };
};

class C_BaseEntity
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void FindNonWorldTimeEntities() = 0;

    u8 pad08[0x90];
    u32 m_fFlags;
    u8 pad9c[0xbc];
    Vector m_vecOrigin;
    u8 pad164[0x374];
    int m_nSolidType;
    u8 pad4dc[0x320];
    bool m_bPredictable;
    u8 pad7fd[0x122f];
    int m_nStuckLast;
    u8 pad1a30[0x758];
    QAngle m_angLocalView;
    u8 pad2194[0xac];
    u8* m_pViewOffsetData;
};

class IHandleEntity
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual C_BaseEntity* GetBaseEntity() = 0;

    u32 m_RefEHandle;
};

class IClientEntityList
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual IHandleEntity* GetClientUnknownFromHandle(const u32* hEnt);
};

struct CEntInfo
{
    IHandleEntity* m_pEntity;
    int m_SerialNumber;
    int m_Pad;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
};

struct CBaseEntityList
{
    void* vftable;
    CEntInfo m_EntPtrArray[0x10000];
};

struct ConVarPred
{
    u8 pad0[0x6c];
    int m_nValue;
};

struct CGlobalVarsBase
{
    u8 pad0[0x30];
    float m_flIntervalPerTick;
};

struct CPrediction
{
    void* vftable;
    int m_nNonWorldTimeEntityCount;
    u32 m_NonWorldTimeEntities[0x2b];
    u8 pad_b8;
    bool m_bEnginePaused;
    u8 pad_ba[2];
    int m_nPreviousStartFrame;
    u8 pad_c0[0x0c];
    int m_nCommandsPredicted;
    bool m_bInPrediction;
    u8 pad_d1[0x0b];
    int m_nServerCommandsAcknowledged;
    u8 pad_e0[0x3c0];
    void* m_pTraceListData;
};

class CMoveHelperClient
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void ResetTouchList() = 0;

    u8 pad08[0x18];
    int m_nTouchListCount;
    u8 pad24[4];
    C_BaseEntity* m_pHostPlayer;
};

struct C_GameMovement
{
    void* vftable;
    C_BaseEntity* m_pPlayer;
    u8 pad10[0x50];
    bool m_bProcessingMovement;
    bool m_bIsStuckCheckSuppressed;
    u8 pad62[0x416];
    void* m_pTraceListData;
};

struct C_PushAwayEnumerator
{
    void* vftable;
    C_BaseEntity** m_ppEntities;
    int m_nCount;
    int m_nMaxCount;
};

extern "C" {
extern CBaseEntityList g_EntityList_141F33F50;
extern u8 g_ClientEntityListRaw[8];
extern ConVarPred* g_pCvarPrediction;
extern void* g_pPhysProps;
extern CGlobalVarsBase* g_pClientGlobals_14171F448;

void CPrediction_SetupMoveImpl(void* pPlayer, void* pCmd, void* pMoveHelper);
void GameMovement_SetupBoundsImpl(void* pPlayer, void** ppTraceListData, float flInterval);
}

// @decomp va=0x140716610 symbol=CPrediction_GetTraceListData status=cleaned name=CPrediction::GetTraceListData subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPrediction_GetTraceListData(CPrediction* self)
{
    return self->m_pTraceListData;
}

// @decomp va=0x140716fa0 symbol=CPrediction_ClearNonWorldTimeEntities status=cleaned name=CPrediction::ClearNonWorldTimeEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_ClearNonWorldTimeEntities(CPrediction* self)
{
    self->m_nNonWorldTimeEntityCount = 0;
}

// @decomp va=0x140716620 symbol=CPrediction_GetNonWorldTimeEntityHandles status=cleaned name=CPrediction::GetNonWorldTimeEntityHandles subsys=client_entities
extern "C" DECOMP_NOINLINE int CPrediction_GetNonWorldTimeEntityHandles(CPrediction* self, u32** ppOutHandles)
{
    *ppOutHandles = self->m_NonWorldTimeEntities;
    return self->m_nNonWorldTimeEntityCount;
}

// @decomp va=0x140717a80 symbol=CPrediction_SetupMove status=cleaned name=CPrediction::SetupMove subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_SetupMove(CPrediction* self, void* pPlayer, void* pCmd, void* pMoveHelper)
{
    (void)self;
    CPrediction_SetupMoveImpl(pPlayer, pCmd, pMoveHelper);
}

// @decomp va=0x140716880 symbol=CPrediction_Init status=cleaned name=CPrediction::Init subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_Init(CPrediction* self)
{
    self->m_nNonWorldTimeEntityCount = 0;
    self->m_bEnginePaused = (g_pCvarPrediction->m_nValue != 0);
}

// @decomp va=0x140716d60 symbol=CPrediction_OnReceivedUncompressedPacket status=cleaned name=CPrediction::OnReceivedUncompressedPacket subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_OnReceivedUncompressedPacket(CPrediction* self)
{
    self->m_nPreviousStartFrame = -1;
    self->m_nCommandsPredicted = 0;
    self->m_bInPrediction = false;
    self->m_nServerCommandsAcknowledged = 0;
}

// @decomp va=0x14071b6a0 symbol=CPrediction_IsEntityPredicted status=cleaned name=CPrediction::IsEntityPredicted subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPrediction_IsEntityPredicted(CPrediction* self, int entnum)
{
    (void)self;
    IHandleEntity* pEnt;
    if (entnum <= -2)
    {
        pEnt = g_EntityList_141F33F50.m_EntPtrArray[0x3ffe - entnum].m_pEntity;
    }
    else
    {
        if (entnum < 0)
        {
            goto fail;
        }
        pEnt = g_EntityList_141F33F50.m_EntPtrArray[entnum].m_pEntity;
    }
    if (!pEnt)
    {
        goto fail;
    }
    C_BaseEntity* pBase = pEnt->GetBaseEntity();
    if (!pBase)
    {
        goto fail;
    }
    return pBase->m_bPredictable;
fail:
    return false;
}

// @decomp va=0x14072b230 symbol=CMoveHelperClient_ResetTouchList status=cleaned name=CMoveHelperClient::ResetTouchList subsys=client_entities
extern "C" DECOMP_NOINLINE void CMoveHelperClient_ResetTouchList(CMoveHelperClient* self)
{
    self->m_nTouchListCount = 0;
}

// @decomp va=0x14072b560 symbol=CMoveHelperClient_GetSurfaceProps status=cleaned name=CMoveHelperClient::GetSurfaceProps subsys=client_entities
extern "C" DECOMP_NOINLINE void* CMoveHelperClient_GetSurfaceProps(CMoveHelperClient* self)
{
    (void)self;
    return g_pPhysProps;
}

// @decomp va=0x14072b220 symbol=CMoveHelperClient_SetHost status=cleaned name=CMoveHelperClient::SetHost subsys=client_entities
extern "C" DECOMP_NOINLINE void CMoveHelperClient_SetHost(CMoveHelperClient* self, C_BaseEntity* pHost)
{
    self->m_pHostPlayer = pHost;
    self->ResetTouchList();
}

// @decomp va=0x14072b610 symbol=CMoveHelperClient_IsWorldEntity status=cleaned name=CMoveHelperClient::IsWorldEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool CMoveHelperClient_IsWorldEntity(CMoveHelperClient* self, const u32* pHandle)
{
    (void)self;
    u32 hWorld;
    if (g_EntityList_141F33F50.m_EntPtrArray[0].m_pEntity)
    {
        hWorld = (u32)(g_EntityList_141F33F50.m_EntPtrArray[0].m_SerialNumber << 16);
    }
    else
    {
        hWorld = 0xFFFFFFFF;
    }
    return *pHandle == hWorld;
}

// @decomp va=0x140804920 symbol=C_GameMovement_SetTraceListData status=cleaned name=C_GameMovement::SetTraceListData subsys=client_entities
extern "C" DECOMP_NOINLINE void C_GameMovement_SetTraceListData(C_GameMovement* self, void* pTraceListData)
{
    self->m_pTraceListData = pTraceListData;
}

// @decomp va=0x140804930 symbol=C_GameMovement_GetTraceListData status=cleaned name=C_GameMovement::GetTraceListData subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameMovement_GetTraceListData(C_GameMovement* self)
{
    return self->m_pTraceListData;
}

// @decomp va=0x1408060a0 symbol=C_GameMovement_Reset status=cleaned name=C_GameMovement::Reset subsys=client_entities
extern "C" DECOMP_NOINLINE void C_GameMovement_Reset(C_GameMovement* self)
{
    self->m_pPlayer = nullptr;
}

// @decomp va=0x14081eba0 symbol=C_GameMovement_GetMovingPlayer status=cleaned name=C_GameMovement::GetMovingPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE C_BaseEntity* C_GameMovement_GetMovingPlayer(C_GameMovement* self)
{
    if (self->m_bProcessingMovement)
    {
        return self->m_pPlayer;
    }
    return nullptr;
}

// @decomp va=0x140805e10 symbol=C_GameMovement_GameMovement_SetupMovementBounds status=cleaned name=C_GameMovement::GameMovement_SetupMovementBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void C_GameMovement_GameMovement_SetupMovementBounds(C_GameMovement* self, void* pPlayer)
{
    GameMovement_SetupBoundsImpl(pPlayer, &self->m_pTraceListData, g_pClientGlobals_14171F448->m_flIntervalPerTick);
}

// @decomp va=0x14081eb70 symbol=C_GameMovement_IsMovingPlayerStuck status=cleaned name=C_GameMovement::IsMovingPlayerStuck subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_GameMovement_IsMovingPlayerStuck(C_GameMovement* self)
{
    if (!self->m_bProcessingMovement || self->m_bIsStuckCheckSuppressed)
    {
        goto fail;
    }
    C_BaseEntity* pPlayer = self->m_pPlayer;
    if (!pPlayer)
    {
        goto fail;
    }
    if (pPlayer->m_nStuckLast > 0)
    {
        return true;
    }
fail:
    return false;
}

// @decomp va=0x140804940 symbol=C_PushAwayEnumerator_EnumEntity status=cleaned name=C_PushAwayEnumerator::EnumEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int C_PushAwayEnumerator_EnumEntity(C_PushAwayEnumerator* self, IHandleEntity* pHandleEntity)
{
    u32 hEnt = pHandleEntity->m_RefEHandle;
    IHandleEntity* pUnk = reinterpret_cast<IClientEntityList*>(g_ClientEntityListRaw)->GetClientUnknownFromHandle(&hEnt);
    if (pUnk)
    {
        C_BaseEntity* pEnt = pUnk->GetBaseEntity();
        if (pEnt && pEnt->m_nSolidType == 17)
        {
            if (self->m_nCount < self->m_nMaxCount)
            {
                self->m_ppEntities[self->m_nCount] = pEnt;
                self->m_nCount++;
            }
        }
    }
    return 0;
}
