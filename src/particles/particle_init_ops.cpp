// Particle Operator Initialization, Emitters & Context Operations
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CParticleCollectionInitOp
{
    u8 _pad00[0x50];
    f32 m_flCurTime;             // +0x50
    u8 _pad54[0x6ac];
    u32 m_nRandomCounter;        // +0x700
    u32 m_nRandomSeed;           // +0x704
};

struct C_OP_InstantaneousEmitterOp
{
    u8 _pad00[0x70];
    f32 m_flMinStartTime;        // +0x70
    f32 m_flMaxStartTime;        // +0x74
};

struct CInstantaneousEmitterCtx
{
    u8 _pad00[0x0c];
    f32 m_flStartTime;           // +0x0c
    f32 m_flActualStartTime;     // +0x10
    u8 m_bHasEmitted;            // +0x14
};

struct C_OP_PositionLockOp
{
    u8 _pad00[0x70];
    s32 m_nControlPoint;         // +0x70
};

struct CPositionLockCtx
{
    Vector m_vecPrevPos;         // +0x00
    u8 m_Transform[0x30];        // +0x0c
};

struct C_OP_SetCPPositionsOp
{
    u8 _pad00[0x70];
    s32 m_nCP1;                  // +0x70
    u8 _pad74[0x10];
    s32 m_nCP2;                  // +0x84
    u8 _pad88[0x10];
    s32 m_nCP3;                  // +0x98
    u8 _pad9c[0x10];
    s32 m_nCP4;                  // +0xac
    u8 _padB0[0x10];
    u8 m_bUseWorldLocation;      // +0xc0
    u8 _padC1[0x03];
    s32 m_nHeadLocation;         // +0xc4
};

struct CPlaceOnGroundCtx
{
    Vector m_vecPos0;            // +0x00
    Vector m_vecPos1;            // +0x0c
    Vector m_vecPos2;            // +0x18
    f32 m_flInitTime;            // +0x24
};

struct C_OP_MaintainSequentialPathOp
{
    u8 _pad00[0x88];
    f32 m_flNumToAssign;         // +0x88
    u8 _pad8C[0x0c];
    f32 m_flMaxDistance;         // +0x98
};

struct CMaintainSeqPathCtx
{
    u32 m_nField00;              // +0x00
    f32 m_flStep;                // +0x04
    u32 m_nField08;              // +0x08
    f32 m_flMaxDistSqr;          // +0x0c
    u32 _pad10;
    Vector m_vecPosA;            // +0x14
    Vector m_vecPosB;            // +0x20
};

extern "C" {
extern const Vector g_vecZeroInit;
extern const Vector g_vecInvalidGroundPos;
extern const f32 g_ParticleRandFloats[4096];

void C_OP_InstantaneousEmitter_Setup(C_OP_InstantaneousEmitterOp* pThis, CParticleCollectionInitOp* pParticles, CInstantaneousEmitterCtx* pCtx, bool bFlag);
void CParticleCollection_GetCPTransform(CParticleCollectionInitOp* pParticles, s32 nCP, f32 flTime, void* pOutMat);
}

// @decomp va=0x140ac8c90 symbol=C_OP_InstantaneousEmitter_ResetContext status=cleaned name=C_OP_InstantaneousEmitter::ResetContext subsys=particles
extern "C" void C_OP_InstantaneousEmitter_ResetContext(C_OP_InstantaneousEmitterOp* pThis, CParticleCollectionInitOp* pParticles, CInstantaneousEmitterCtx* pCtx)
{
    C_OP_InstantaneousEmitter_Setup(pThis, pParticles, pCtx, true);
    pCtx->m_flStartTime = pParticles->m_flCurTime;
    pCtx->m_bHasEmitted = 1;
    f32 flMax = pThis->m_flMaxStartTime;
    f32 flMin = pThis->m_flMinStartTime;
    if (flMax > 0.0f)
    {
        u32 nIdx = pParticles->m_nRandomCounter;
        pParticles->m_nRandomCounter = nIdx + 1;
        pCtx->m_flActualStartTime = (flMax - flMin) * g_ParticleRandFloats[(pParticles->m_nRandomSeed + nIdx) & 0xfff] + flMin;
        return;
    }
    pCtx->m_flActualStartTime = flMin;
}

// @decomp va=0x140ad5800 symbol=C_OP_PositionLock_InitializeContextData status=cleaned name=C_OP_PositionLock::InitializeContextData subsys=particles
extern "C" void C_OP_PositionLock_InitializeContextData(C_OP_PositionLockOp* pThis, CParticleCollectionInitOp* pParticles, CPositionLockCtx* pCtx)
{
    pCtx->m_vecPrevPos.x = g_vecZeroInit.x;
    pCtx->m_vecPrevPos.y = g_vecZeroInit.y;
    pCtx->m_vecPrevPos.z = g_vecZeroInit.z;
    CParticleCollection_GetCPTransform(pParticles, pThis->m_nControlPoint, pParticles->m_flCurTime, pCtx->m_Transform);
}

// @decomp va=0x140ad8640 symbol=C_OP_SetControlPointPositions_GetControlPointMask status=cleaned name=C_OP_SetControlPointPositions::GetControlPointMask subsys=particles
extern "C" u64 C_OP_SetControlPointPositions_GetControlPointMask(C_OP_SetCPPositionsOp* pThis)
{
    u64 nMask = 0;
    nMask |= (1ull << pThis->m_nCP4);
    nMask |= (1ull << pThis->m_nCP3);
    nMask |= (1ull << pThis->m_nCP2);
    nMask |= (1ull << pThis->m_nCP1);
    u64 nResult = (u64)(s64)(s32)nMask;
    if (!pThis->m_bUseWorldLocation)
        nResult |= (1ull << pThis->m_nHeadLocation);
    return nResult;
}

// @decomp va=0x140adc8c0 symbol=C_OP_MovementPlaceOnGround_InitializeContextData status=cleaned name=C_OP_MovementPlaceOnGround::InitializeContextData subsys=particles
extern "C" void C_OP_MovementPlaceOnGround_InitializeContextData(void* /*pThis*/, CParticleCollectionInitOp* pParticles, CPlaceOnGroundCtx* pCtx)
{
    pCtx->m_vecPos0.x = g_vecInvalidGroundPos.x;
    pCtx->m_vecPos0.y = g_vecInvalidGroundPos.y;
    pCtx->m_vecPos0.z = g_vecInvalidGroundPos.z;
    pCtx->m_vecPos1.x = g_vecInvalidGroundPos.x;
    pCtx->m_vecPos1.y = g_vecInvalidGroundPos.y;
    pCtx->m_vecPos1.z = g_vecInvalidGroundPos.z;
    pCtx->m_vecPos2.x = g_vecInvalidGroundPos.x;
    pCtx->m_vecPos2.y = g_vecInvalidGroundPos.y;
    pCtx->m_vecPos2.z = g_vecInvalidGroundPos.z;
    pCtx->m_flInitTime = pParticles->m_flCurTime;
}

// @decomp va=0x140aded50 symbol=C_OP_MaintainSequentialPath_InitializeContextData status=cleaned name=C_OP_MaintainSequentialPath::InitializeContextData subsys=particles
extern "C" void C_OP_MaintainSequentialPath_InitializeContextData(C_OP_MaintainSequentialPathOp* pThis, CParticleCollectionInitOp* /*pParticles*/, CMaintainSeqPathCtx* pCtx)
{
    pCtx->m_nField00 = 0;
    f32 flNum = pThis->m_flNumToAssign;
    pCtx->m_flStep = (flNum > 1.0f) ? (1.0f / (flNum - 1.0f)) : 0.0f;
    pCtx->m_nField08 = 1;
    f32 flDistSqr = pThis->m_flMaxDistance * pThis->m_flMaxDistance;
    pCtx->m_flMaxDistSqr = flDistSqr;
    if (flDistSqr > 0.0f)
    {
        pCtx->m_vecPosA.x = g_vecInvalidGroundPos.x;
        pCtx->m_vecPosA.y = g_vecInvalidGroundPos.y;
        pCtx->m_vecPosA.z = g_vecInvalidGroundPos.z;
        pCtx->m_vecPosB.x = g_vecInvalidGroundPos.x;
        pCtx->m_vecPosB.y = g_vecInvalidGroundPos.y;
        pCtx->m_vecPosB.z = g_vecInvalidGroundPos.z;
    }
}
