// Particle Simulation, Physics Force & Player Network Field Helpers
// Source Engine particles / entity simulation module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

struct INetNotifySim
{
    virtual void OnFieldChanged(void* pField) = 0; // +0x00
};

struct CPlayerStateSim
{
    u8 _pad00[0x499];
    u8 m_bFlag499;               // +0x499
    u8 _pad49A[0x926];
    u8 m_bFlagDC0;               // +0xdc0
    u8 _padDC1[0x4ccf];
    u8 m_Notify5A90[0x7c];       // +0x5a90
    u32 m_nBitFlags5B0C;         // +0x5b0c
    u8 _pad5B10[0x180];
    u8 m_bState5C90;             // +0x5c90
    u8 _pad5C91[0x6fc];
    u8 m_bFlag638D;              // +0x638d
    u8 _pad638E;
    u8 m_bDirty638F;             // +0x638f
    u8 _pad6390[0x2cd];
    u8 m_bCached665D;            // +0x665d
    u8 _pad665E[0x6b6];
    u8 m_bFlag6D14;              // +0x6d14
    u8 _pad6D15[0x0f];
    u8 m_bFlag6D24;              // +0x6d24
};

class CBaseEntCheckSim
{
public:
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v10() = 0; virtual void _v11() = 0;
    virtual void _v12() = 0; virtual void _v13() = 0; virtual void _v14() = 0; virtual void _v15() = 0;
    virtual void _v16() = 0; virtual void _v17() = 0; virtual void _v18() = 0; virtual void _v19() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0; virtual void _v23() = 0;
    virtual void _v24() = 0; virtual void _v25() = 0; virtual void _v26() = 0; virtual void _v27() = 0;
    virtual void _v28() = 0; virtual void _v29() = 0; virtual void _v30() = 0; virtual void _v31() = 0;
    virtual void _v32() = 0; virtual void _v33() = 0; virtual void _v34() = 0; virtual void _v35() = 0;
    virtual void _v36() = 0; virtual void _v37() = 0; virtual void _v38() = 0; virtual void _v39() = 0;
    virtual void _v40() = 0; virtual void _v41() = 0; virtual void _v42() = 0; virtual void _v43() = 0;
    virtual void _v44() = 0; virtual void _v45() = 0; virtual void _v46() = 0; virtual void _v47() = 0;
    virtual void _v48() = 0; virtual void _v49() = 0; virtual void _v50() = 0; virtual void _v51() = 0;
    virtual void _v52() = 0; virtual void _v53() = 0; virtual void _v54() = 0; virtual void _v55() = 0;
    virtual void _v56() = 0; virtual void _v57() = 0; virtual void _v58() = 0; virtual void _v59() = 0;
    virtual void _v60() = 0; virtual void _v61() = 0; virtual void _v62() = 0; virtual void _v63() = 0;
    virtual void _v64() = 0; virtual void _v65() = 0; virtual void _v66() = 0; virtual void _v67() = 0;
    virtual void _v68() = 0; virtual void _v69() = 0; virtual void _v70() = 0; virtual void _v71() = 0;
    virtual void _v72() = 0; virtual void _v73() = 0; virtual void _v74() = 0; virtual void _v75() = 0;
    virtual void _v76() = 0; virtual void _v77() = 0; virtual void _v78() = 0; virtual void _v79() = 0;
    virtual void _v80() = 0; virtual void _v81() = 0; virtual void _v82() = 0; virtual void _v83() = 0;
    virtual void _v84() = 0; virtual void _v85() = 0; virtual void _v86() = 0; virtual void _v87() = 0;
    virtual void _v88() = 0; virtual void _v89() = 0; virtual void _v90() = 0; virtual void _v91() = 0;
    virtual void _v92() = 0;
    virtual bool IsPlayer() = 0; // +0x2e8 (slot 93)
};

struct CPhysOwnerHandle
{
    u8 _pad00[0x08];
    s32 m_nHandle;               // +0x08
};

struct CPhysUserData
{
    u8 _pad00[0x18];
    CPhysOwnerHandle* m_pOwner;  // +0x18
};

struct CPhysBodyInner
{
    u8 _pad00[0x270];
    CPhysUserData* m_pUserData;  // +0x270
};

struct CPhysicsObjectSim
{
    u8 _pad00[0x08];
    CPhysBodyInner* m_pBody;     // +0x08
};

struct CPhysForceCmd
{
    s32 m_nOwnerHandle;          // +0x00
    Vector m_vecForce;           // +0x04
    u32 m_nMode;                 // +0x10
    Vector m_vecPos;             // +0x14
};

struct CPhysAsyncQueueState
{
    void* m_pSlot0;              // +0x00
    void* m_pSlot8;              // +0x08
};

extern "C" {
extern CPhysAsyncQueueState* g_pPhysAsyncState;
extern u8 g_bPhysAsyncEnabled;
extern u8 g_PhysAsyncQueueObj[64];

u8 CPlayer_EvalStateBF6880(CPlayerStateSim* pPlayer);
bool CBaseCombatCharacter_CheckSpawn381(CPlayerStateSim* pPlayer);
void CPlayer_InitSpawnStateDDCF50(CPlayerStateSim* pPlayer);
void CPlayer_NotifySpawnB468C0(CPlayerStateSim* pPlayer);
bool PlayerHelper_BFD270(CBaseEntCheckSim* pPlayer);
bool PlayerHelper_BFD390(CBaseEntCheckSim* pPlayer);
bool PlayerHelper_BFD450(CBaseEntCheckSim* pPlayer);
void PhysQueue_EnqueueForceCmd(void* pQueue, const CPhysForceCmd* pCmd);
void PhysWorld_ExecuteForceCmd(const CPhysForceCmd* pCmd);
}

static __forceinline void SetNetVarFloatWithNotify(u8* pBase, size_t nFieldOff, size_t nNotifyOff, f32 flNewVal)
{
    u8* pField = pBase + nFieldOff;
    if (*(f32*)pField != flNewVal)
    {
        INetNotifySim* pNotify = (INetNotifySim*)(pField - (nFieldOff - nNotifyOff));
        pNotify->OnFieldChanged(pField);
        *(f32*)pField = flNewVal;
    }
}

static __forceinline void SetPlayerState5C90(CPlayerStateSim* pThis, u8 bVal)
{
    if (pThis->m_bState5C90 != bVal)
    {
        ((INetNotifySim*)pThis->m_Notify5A90)->OnFieldChanged(&pThis->m_bState5C90);
        pThis->m_bState5C90 = bVal;
    }
    pThis->m_bCached665D = CPlayer_EvalStateBF6880(pThis);
    u8 bActive = (pThis->m_bFlag6D14 != 0 || pThis->m_bFlag6D24 != 0) ? 1 : 0;
    if (pThis->m_bFlag638D != bActive)
    {
        pThis->m_bFlag638D = bActive;
        pThis->m_bDirty638F = 1;
    }
}

// @decomp va=0x140bcbbc0 symbol=Entity_SetNetFloat_5AC8 status=cleaned name=CPlayer::SetNetFloat_5AC8 subsys=particles
extern "C" void Entity_SetNetFloat_5AC8(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x5ac8, 0x5a90, flVal); }

// @decomp va=0x140be8f00 symbol=CPlayer_AddNetFloat_5ACC status=cleaned name=CPlayer::AddNetFloat_5ACC subsys=particles
extern "C" void CPlayer_AddNetFloat_5ACC(u8* pThis, f32 flDelta)
{
    u8* pField = pThis + 0x5acc;
    f32 flCur = *(f32*)pField;
    f32 flSum = flCur + flDelta;
    f32 flClamped = (100.0f < flSum) ? 100.0f : flSum;
    if (flCur != flClamped)
    {
        ((INetNotifySim*)(pField - 0x3c))->OnFieldChanged(pField);
        *(f32*)pField = flClamped;
    }
}

// @decomp va=0x140bf2a80 symbol=CPlayer_CheckSpawnState381 status=cleaned name=CPlayer::CheckSpawnState381 subsys=particles
extern "C" bool CPlayer_CheckSpawnState381(CPlayerStateSim* pThis)
{
    if (!CBaseCombatCharacter_CheckSpawn381(pThis))
        return false;
    CPlayer_InitSpawnStateDDCF50(pThis);
    if (!pThis->m_bFlag499 && pThis->m_bFlagDC0)
        CPlayer_NotifySpawnB468C0(pThis);
    return true;
}

// @decomp va=0x140bf6700 symbol=Entity_SetNetFloat_687C status=cleaned name=CPlayer::SetNetFloat_687C subsys=particles
extern "C" void Entity_SetNetFloat_687C(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x687c, 0x6870, flVal); }

// @decomp va=0x140bf6740 symbol=Entity_SetNetFloat_6880 status=cleaned name=CPlayer::SetNetFloat_6880 subsys=particles
extern "C" void Entity_SetNetFloat_6880(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x6880, 0x6870, flVal); }

// @decomp va=0x140bf6780 symbol=CPlayer_EnableState5C90 status=cleaned name=CPlayer::EnableState5C90 subsys=particles
extern "C" void CPlayer_EnableState5C90(CPlayerStateSim* pThis) { SetPlayerState5C90(pThis, 1); }

// @decomp va=0x140bf6800 symbol=CPlayer_DisableState5C90 status=cleaned name=CPlayer::DisableState5C90 subsys=particles
extern "C" void CPlayer_DisableState5C90(CPlayerStateSim* pThis) { SetPlayerState5C90(pThis, 0); }

// @decomp va=0x140bf72c0 symbol=Entity_SetNetFloat_5ACC status=cleaned name=CPlayer::SetNetFloat_5ACC subsys=particles
extern "C" void Entity_SetNetFloat_5ACC(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x5acc, 0x5a90, flVal); }

// @decomp va=0x140bf7300 symbol=Entity_SetNetFloat_5AD0 status=cleaned name=CPlayer::SetNetFloat_5AD0 subsys=particles
extern "C" void Entity_SetNetFloat_5AD0(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x5ad0, 0x5a90, flVal); }

// @decomp va=0x140bfd220 symbol=Script_CheckPlayer_BFD220 status=cleaned name=Script_CheckPlayer_BFD220 subsys=particles
extern "C" bool Script_CheckPlayer_BFD220(CBaseEntCheckSim* pEnt)
{
    if (!pEnt)
    {
        DevWarning_8ddb70("IsPlayingFirstPersonAnimation(): No entity given\n");
        return false;
    }
    if (!pEnt->IsPlayer())
    {
        DevWarning_8ddb70("IsPlayingFirstPersonAnimation(): Given entity is not a player\n");
        return false;
    }
    return PlayerHelper_BFD270(pEnt);
}

// @decomp va=0x140bfd340 symbol=Script_CheckPlayer_BFD340 status=cleaned name=Script_CheckPlayer_BFD340 subsys=particles
extern "C" bool Script_CheckPlayer_BFD340(CBaseEntCheckSim* pEnt)
{
    if (!pEnt)
    {
        DevWarning_8ddb70("IsPlayingFirstAndThirdPersonAnimation(): No entity given\n");
        return false;
    }
    if (!pEnt->IsPlayer())
    {
        DevWarning_8ddb70("IsPlayingFirstAndThirdPersonAnimation(): Given entity is not a player\n");
        return false;
    }
    return PlayerHelper_BFD390(pEnt);
}

// @decomp va=0x140bfd400 symbol=Script_CheckPlayer_BFD400 status=cleaned name=Script_CheckPlayer_BFD400 subsys=particles
extern "C" bool Script_CheckPlayer_BFD400(CBaseEntCheckSim* pEnt)
{
    if (!pEnt)
    {
        DevWarning_8ddb70("IsPlayingParentedFirstAndThirdPersonAnimation(): No entity given\n");
        return false;
    }
    if (!pEnt->IsPlayer())
    {
        DevWarning_8ddb70("IsPlayingParentedFirstAndThirdPersonAnimation(): Given entity is not a player\n");
        return false;
    }
    return PlayerHelper_BFD450(pEnt);
}

// @decomp va=0x140bfe6e0 symbol=Entity_SetNetFloat_65C0 status=cleaned name=CPlayer::SetNetFloat_65C0 subsys=particles
extern "C" void Entity_SetNetFloat_65C0(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x65c0, 0x6590, flVal); }

// @decomp va=0x140bfe720 symbol=Entity_SetNetFloat_65C4 status=cleaned name=CPlayer::SetNetFloat_65C4 subsys=particles
extern "C" void Entity_SetNetFloat_65C4(u8* pThis, f32 flVal) { SetNetVarFloatWithNotify(pThis, 0x65c4, 0x6590, flVal); }

// @decomp va=0x140f51db0 symbol=PhysicsObject_ApplyForceOffset status=cleaned name=PhysicsObject::ApplyForceOffset subsys=particles
extern "C" void PhysicsObject_ApplyForceOffset(CPhysicsObjectSim* pThis, const Vector* pForce, const Vector* pPos)
{
    CPhysUserData* pUser = pThis->m_pBody->m_pUserData;
    f32 fx = pForce->x * 60.0f;
    f32 fy = pForce->y * 60.0f;
    f32 fz = pForce->z * 60.0f;
    CPhysForceCmd cmd;
    cmd.m_nOwnerHandle = pUser->m_pOwner ? pUser->m_pOwner->m_nHandle : -1;
    cmd.m_vecForce.x = fx;
    cmd.m_vecForce.y = fy;
    cmd.m_vecForce.z = fz;
    cmd.m_nMode = 1;
    cmd.m_vecPos.x = pPos->x;
    cmd.m_vecPos.y = pPos->y;
    cmd.m_vecPos.z = pPos->z;
    CPhysAsyncQueueState* pState = g_pPhysAsyncState;
    if (pState && pState->m_pSlot0 && pState->m_pSlot8 && g_bPhysAsyncEnabled)
    {
        PhysQueue_EnqueueForceCmd(g_PhysAsyncQueueObj, &cmd);
        return;
    }
    PhysWorld_ExecuteForceCmd(&cmd);
}
