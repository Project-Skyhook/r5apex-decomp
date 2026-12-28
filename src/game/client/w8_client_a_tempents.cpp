#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client temporary entity dispatch wrappers
// ---------------------------------------------------------------------------

struct VectorTEW8
{
    float x, y, z;
};

struct CBaseEntityTEW8
{
    u8  pad_00[0x08];
    s32 m_nRefEHandle; // +0x08
};

struct C_TempEntsVtblW8
{
    void* vfunc_0;
    bool (*SuppressTE)(void* pThis, void* pFilter); // +0x08
};

struct C_TempEntsBaseW8
{
    C_TempEntsVtblW8* vtbl;
};

struct IViewRenderBeamsVtblW8
{
    u8 pad_00[0x48];
    void (*CreateBeamEntPoint)(
        void* pThis, s32 startEnt, const void* end, s32 endEnt,
        const void* pModel, s32 haloIndex, s32 haloScale,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float r, float g,
        s32 flags, float frameRate, float speed, float a, float b); // +0x48
    u8 pad_50[0x18];
    void (*CreateBeamRing)(
        void* pThis, s32 startEnt, s32 endEnt, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float speed, float a,
        s32 flags, float frameRate, float r, float g, float b, s32 extra); // +0x68
    u8 pad_70[0x08];
    void (*CreateBeamRingPoint)(
        void* pThis, const VectorTEW8* center, float startRadius, float endRadius,
        s32 modelIndex, s32 haloIndex, float startFrame, float life,
        float width, float endWidth, float fadeLength, float amplitude,
        float speed, float a, s32 flags, float frameRate, float r, float g,
        float b, s32 extra); // +0x78
    u8 pad_80[0x18];
    void (*CreateBeamFollow)(
        void* pThis, s32 startEnt, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float r, float g, float b, float a); // +0x98
};

struct IViewRenderBeamsVtblEntsW8
{
    u8 pad_00[0x38];
    void (*CreateBeamEnts)(
        void* pThis, s32 startEnt, s32 endEnt, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float speed, float a,
        s32 flags, float frameRate, float r, float g, float b, s32 extra); // +0x38
};

struct IViewRenderBeamsVtblPtsW8
{
    u8 pad_00[0x58];
    void (*CreateBeamPoints)(
        void* pThis, const VectorTEW8* start, const VectorTEW8* end,
        s32 modelIndex, s32 haloIndex, float startFrame, float life,
        float width, float endWidth, float fadeLength, float amplitude,
        float speed, float a, s32 flags, float frameRate,
        float r, float g, float b); // +0x58
};

struct IViewRenderBeamsEntsW8
{
    IViewRenderBeamsVtblEntsW8* vtbl;
};

struct IViewRenderBeamsPtsW8
{
    IViewRenderBeamsVtblPtsW8* vtbl;
};

struct IViewRenderBeamsW8
{
    IViewRenderBeamsVtblW8* vtbl;
};

struct IEffectsVtblW8
{
    u8 pad_00[0x38];
    void (*Smoke)(
        void* pThis, const VectorTEW8* origin, const void* pModel,
        const void* pA, const void* pB, float scale, float framerate,
        s32 nFlags, s32 nExtra, s32 nExtra2); // +0x38
    u8 pad_40[0x18];
    void (*Spark)(
        void* pThis, s32 a, s32 b, const VectorTEW8* origin,
        const void* pMagnitude, const void* pTrailLength,
        s32 dir, s32 extra); // +0x58
};

struct IEffectsW8
{
    IEffectsVtblW8* vtbl;
};

struct C_TEExplosionW8
{
    u8         pad_00[0x18];
    VectorTEW8 m_vecOrigin;      // +0x18
    u8         pad_24[0x04];
    float      m_flScale;        // +0x28
    s32        m_nFlags;         // +0x2c
    s32        m_nRadius;        // +0x30
    VectorTEW8 m_vecNormal;      // +0x34
    u8         m_chMaterialType; // +0x40
    u8         pad_41[0x03];
    s32        m_nMagnitude;     // +0x44
    s32        m_nModelIndex;    // +0x48
    s32        m_nFrameRate;     // +0x4c
    s32        m_nAttachment;    // +0x50
    s32        m_nEntIndex;      // +0x54
    s32        m_hOwner;         // +0x58
    s32        m_hInflictor;     // +0x5c
    u8         pad_60[0x10];
    u8         m_bHasNormal;     // +0x70
};

struct C_TEShatterSurfaceW8
{
    u8         pad_00[0x18];
    VectorTEW8 m_vecOrigin;    // +0x18
    VectorTEW8 m_vecAngles;    // +0x24
    VectorTEW8 m_vecForce;     // +0x30
    VectorTEW8 m_vecForcePos;  // +0x3c
    float      m_flWidth;      // +0x48
    float      m_flHeight;     // +0x4c
    float      m_flShardSize;  // +0x50
    u8         pad_54[0x0c];
    s32        m_nSurfaceType; // +0x60
};

extern "C"
{
    extern IViewRenderBeamsW8     g_pViewRenderBeamsTEW8;
    extern IViewRenderBeamsEntsW8 g_pViewRenderBeamsEntsTEW8;
    extern IViewRenderBeamsPtsW8  g_pViewRenderBeamsPtsTEW8;
    extern IEffectsW8             g_pEffectsTEW8;
    extern C_TEExplosionW8        g_TEExplosionW8;
    extern C_TEShatterSurfaceW8   g_TEShatterSurfaceW8;

    void TE_Explosion_Create(C_TEExplosionW8* pThis, s32 nFlags, float a, float b);
    void TE_ShatterSurface_Create(C_TEShatterSurfaceW8* pThis, s32 nFlags, float a, float b);
}

extern "C" {

// @decomp va=0x1406cc330 symbol=CTempEntsSystem_BeamEntPointW8 status=cleaned name=C_TempEntsSystem::vfunc_2 subsys=client_entities
void CTempEntsSystem_BeamEntPointW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 nStartEntity, const void* pEnd,
    s32 nEndEntity, const void* pModel, s32 nHaloIndex, s32 nHaloScale,
    s32 nFlags, s32 nFrameRate, float flLife, float flWidth, float flEndWidth,
    s32 nFadeLength, float flAmplitude, s32 r, s32 g, s32 b, s32 a, s32 nSpeed)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsTEW8.vtbl->CreateBeamEntPoint(
            &g_pViewRenderBeamsTEW8,
            nStartEntity,
            pEnd,
            nEndEntity,
            pModel,
            nHaloIndex,
            nHaloScale,
            0.0f,
            flLife,
            flWidth,
            flEndWidth,
            static_cast<float>(nFadeLength),
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(static_cast<float>(nSpeed) * 0.1),
            nFlags,
            static_cast<float>(nFrameRate) * 0.1f,
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b));
    }
}

// @decomp va=0x1406cc4b0 symbol=CTempEntsSystem_BeamEntsW8 status=cleaned name=C_TempEntsSystem::vfunc_3 subsys=client_entities
void CTempEntsSystem_BeamEntsW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 nStartEntity, s32 nEndEntity,
    s32 nModelIndex, s32 nHaloIndex, s32 nFlags, s32 nFrameRate,
    float flLife, float flWidth, float flEndWidth, s32 nFadeLength,
    float flAmplitude, s32 r, s32 g, s32 b, s32 a, s32 nSpeed)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsEntsTEW8.vtbl->CreateBeamEnts(
            &g_pViewRenderBeamsEntsTEW8,
            nStartEntity,
            nEndEntity,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            flEndWidth,
            static_cast<float>(nFadeLength),
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(static_cast<float>(nSpeed) * 0.1),
            nFlags,
            static_cast<float>(static_cast<float>(nFrameRate) * 0.1),
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b),
            -1);
    }
}

// @decomp va=0x1406cc630 symbol=CTempEntsSystem_BeamFollowW8 status=cleaned name=C_TempEntsSystem::vfunc_4 subsys=client_entities
void CTempEntsSystem_BeamFollowW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 nEntIndex, s32 nModelIndex,
    s32 nHaloIndex, float flLife, float flWidth, float flEndWidth,
    float flFadeLength, float r, float g, float b, float a)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsTEW8.vtbl->CreateBeamFollow(
            &g_pViewRenderBeamsTEW8,
            nEntIndex,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            flEndWidth,
            flFadeLength,
            r, g, b, a);
    }
}

// @decomp va=0x1406cc700 symbol=CTempEntsSystem_BeamPointsW8 status=cleaned name=C_TempEntsSystem::vfunc_5 subsys=client_entities
void CTempEntsSystem_BeamPointsW8(
    C_TempEntsBaseW8* pThis, void* pFilter, const VectorTEW8* pStart,
    const VectorTEW8* pEnd, s32 nModelIndex, s32 nHaloIndex, s32 nFlags,
    s32 nFrameRate, float flLife, float flWidth, float flEndWidth,
    s32 nFadeLength, float flAmplitude, s32 r, s32 g, s32 b, s32 a, s32 nSpeed)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsPtsTEW8.vtbl->CreateBeamPoints(
            &g_pViewRenderBeamsPtsTEW8,
            pStart,
            pEnd,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            flEndWidth,
            static_cast<float>(nFadeLength),
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(nSpeed * 0.1),
            nFlags,
            static_cast<float>(static_cast<float>(nFrameRate) * 0.1),
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b));
    }
}

// @decomp va=0x1406cc870 symbol=CTempEntsSystem_BeamRingW8 status=cleaned name=C_TempEntsSystem::vfunc_6 subsys=client_entities
void CTempEntsSystem_BeamRingW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 nStartEntity, s32 nEndEntity,
    s32 nModelIndex, s32 nHaloIndex, s32 nFlags, s32 nFrameRate,
    float flLife, float flWidth, float flEndWidth, s32 nFadeLength,
    float flAmplitude, s32 r, s32 g, s32 b, s32 a, s32 nSpeed)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsEntsTEW8.vtbl->CreateBeamEnts(
            &g_pViewRenderBeamsEntsTEW8,
            nStartEntity,
            nEndEntity,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            flEndWidth,
            static_cast<float>(nFadeLength),
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(nSpeed * 0.1),
            nFlags,
            static_cast<float>(nFrameRate * 0.1),
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b),
            8);
    }
}

// @decomp va=0x1406cc9f0 symbol=CTempEntsSystem_BeamRingPointW8 status=cleaned name=C_TempEntsSystem::vfunc_7 subsys=client_entities
void CTempEntsSystem_BeamRingPointW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 nStartEntity, s32 nEndEntity,
    s32 nModelIndex, s32 nHaloIndex, s32 nFlags, s32 nFrameRate,
    float flLife, float flWidth, s32 nFadeLength, float flAmplitude,
    s32 r, s32 g, s32 b, s32 a, s32 nSpeed, s32 nExtra)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsTEW8.vtbl->CreateBeamRing(
            &g_pViewRenderBeamsTEW8,
            nStartEntity,
            nEndEntity,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            static_cast<float>(nFadeLength * 0.1),
            0.0f,
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(nSpeed * 0.1),
            nFlags,
            static_cast<float>(nFrameRate * 0.1),
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b),
            nExtra);
    }
}

// @decomp va=0x1406ccb80 symbol=CTempEntsSystem_BeamRingPointVecW8 status=cleaned name=C_TempEntsSystem::vfunc_8 subsys=client_entities
void CTempEntsSystem_BeamRingPointVecW8(
    C_TempEntsBaseW8* pThis, void* pFilter, const VectorTEW8* pCenter, float flStartRadius,
    float flEndRadius, s32 nModelIndex, s32 nHaloIndex, s32 nFlags, s32 nFrameRate,
    float flLife, float flWidth, s32 nFadeLength, float flAmplitude,
    s32 r, s32 g, s32 b, s32 a, s32 nSpeed, s32 nExtra)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pViewRenderBeamsTEW8.vtbl->CreateBeamRingPoint(
            &g_pViewRenderBeamsTEW8,
            pCenter,
            flStartRadius,
            flEndRadius,
            nModelIndex,
            nHaloIndex,
            0.0f,
            flLife,
            flWidth,
            static_cast<float>(nFadeLength * 0.1),
            0.0f,
            flAmplitude,
            static_cast<float>(a),
            static_cast<float>(nSpeed * 0.1),
            nFlags,
            static_cast<float>(nFrameRate * 0.1),
            static_cast<float>(r),
            static_cast<float>(g),
            static_cast<float>(b),
            nExtra);
    }
}

// @decomp va=0x1406ccd40 symbol=CTempEntsSystem_SmokeW8 status=cleaned name=C_TempEntsSystem::vfunc_10 subsys=client_entities
void CTempEntsSystem_SmokeW8(
    C_TempEntsBaseW8* pThis, void* pFilter, const VectorTEW8* pOrigin,
    const void* pModel, const void* pA, const void* pB, s32 nFlags,
    s32 nScale, s32 nFrameRate, float flUnknown, s32 nExtra)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pEffectsTEW8.vtbl->Smoke(
            &g_pEffectsTEW8,
            pOrigin,
            pModel,
            pA,
            pB,
            static_cast<float>(nScale),
            flUnknown,
            nFrameRate,
            nFlags,
            nExtra);
    }
}

// @decomp va=0x1406ccde0 symbol=CTempEntsSystem_ExplosionW8 status=cleaned name=C_TempEntsSystem::vfunc_11 subsys=client_entities
void CTempEntsSystem_ExplosionW8(
    C_TempEntsBaseW8* pThis, void* pFilter, const VectorTEW8* pOrigin, float flScale,
    s32 nFlags, s32 nRadius, s32 nMagnitude, s32 nModelIndex, s32 nFrameRate,
    s32 nAttachment, s32 nEntIndex, const VectorTEW8* pNormal, u8 chMaterialType,
    CBaseEntityTEW8* pOwner, CBaseEntityTEW8* pInflictor)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_TEExplosionW8.m_nFlags = nFlags;
        g_TEExplosionW8.m_nRadius = nRadius;
        g_TEExplosionW8.m_flScale = flScale;
        g_TEExplosionW8.m_vecOrigin.x = pOrigin->x;
        g_TEExplosionW8.m_vecOrigin.y = pOrigin->y;
        g_TEExplosionW8.m_vecOrigin.z = pOrigin->z;
        float nx, ny, nz;
        if (pNormal)
        {
            VectorTEW8 tmp = *pNormal;
            nx = tmp.x;
            ny = tmp.y;
            nz = tmp.z;
        }
        else
        {
            nx = 0.0f;
            ny = 0.0f;
            nz = 1.0f;
        }
        g_TEExplosionW8.m_chMaterialType = chMaterialType;
        g_TEExplosionW8.m_nMagnitude = nMagnitude;
        g_TEExplosionW8.m_nModelIndex = nModelIndex;
        g_TEExplosionW8.m_nFrameRate = nFrameRate;
        g_TEExplosionW8.m_nAttachment = nAttachment;
        g_TEExplosionW8.m_nEntIndex = nEntIndex;
        g_TEExplosionW8.m_vecNormal.x = nx;
        g_TEExplosionW8.m_vecNormal.y = ny;
        g_TEExplosionW8.m_vecNormal.z = nz;
        g_TEExplosionW8.m_bHasNormal = 1;
        g_TEExplosionW8.m_hOwner = pOwner ? pOwner->m_nRefEHandle : -1;
        g_TEExplosionW8.m_hInflictor = pInflictor ? pInflictor->m_nRefEHandle : -1;
        TE_Explosion_Create(&g_TEExplosionW8, 1, 0.0f, 0.0f);
    }
}

// @decomp va=0x1406ccf50 symbol=CTempEntsSystem_ShatterSurfaceW8 status=cleaned name=C_TempEntsSystem::vfunc_12 subsys=client_entities
void CTempEntsSystem_ShatterSurfaceW8(
    C_TempEntsBaseW8* pThis, void* pFilter, const VectorTEW8* pOrigin,
    const VectorTEW8* pAngles, const VectorTEW8* pForce, const VectorTEW8* pForcePos,
    float flWidth, float flHeight, float flShardSize, s32 nSurfaceType)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_TEShatterSurfaceW8.m_vecOrigin.x = pOrigin->x;
        g_TEShatterSurfaceW8.m_vecOrigin.y = pOrigin->y;
        g_TEShatterSurfaceW8.m_vecOrigin.z = pOrigin->z;
        g_TEShatterSurfaceW8.m_vecAngles.x = pAngles->x;
        g_TEShatterSurfaceW8.m_vecAngles.y = pAngles->y;
        g_TEShatterSurfaceW8.m_vecAngles.z = pAngles->z;
        g_TEShatterSurfaceW8.m_vecForce.x = pForce->x;
        g_TEShatterSurfaceW8.m_vecForce.y = pForce->y;
        g_TEShatterSurfaceW8.m_vecForce.z = pForce->z;
        g_TEShatterSurfaceW8.m_vecForcePos.x = pForcePos->x;
        g_TEShatterSurfaceW8.m_vecForcePos.y = pForcePos->y;
        g_TEShatterSurfaceW8.m_vecForcePos.z = pForcePos->z;
        g_TEShatterSurfaceW8.m_flWidth = flWidth;
        g_TEShatterSurfaceW8.m_flHeight = flHeight;
        g_TEShatterSurfaceW8.m_flShardSize = flShardSize;
        g_TEShatterSurfaceW8.m_nSurfaceType = nSurfaceType;
        TE_ShatterSurface_Create(&g_TEShatterSurfaceW8, 1, 0.0f, 0.0f);
    }
}

// @decomp va=0x1406cd070 symbol=CTempEntsSystem_SparkW8 status=cleaned name=C_TempEntsSystem::vfunc_13 subsys=client_entities
void CTempEntsSystem_SparkW8(
    C_TempEntsBaseW8* pThis, void* pFilter, s32 a, s32 b, const VectorTEW8* pOrigin,
    const void* pMag, const void* pTrail, s32 nDir, s32 nExtra)
{
    if (!pThis->vtbl->SuppressTE(pThis, pFilter))
    {
        g_pEffectsTEW8.vtbl->Spark(
            &g_pEffectsTEW8, a, b, pOrigin, pMag, pTrail, nDir, nExtra);
    }
}

} // extern "C"
