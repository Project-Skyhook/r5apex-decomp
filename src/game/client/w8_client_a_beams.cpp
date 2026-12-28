#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client beam tempents and CViewRenderBeams helpers
// ---------------------------------------------------------------------------

struct VectorBW8
{
    float x, y, z;
};

struct C_TEBeamBaseW8
{
    u8        pad_00[0x18];
    s32       m_nModelIndex; // +0x18
    s32       m_nHaloIndex;  // +0x1c
    s32       m_nStartFrame; // +0x20
    s32       m_nFrameRate;  // +0x24
    float     m_flLife;      // +0x28
    float     m_flWidth;     // +0x2c
    float     m_flEndWidth;  // +0x30
    s32       m_nFadeLength; // +0x34
    float     m_flAmplitude; // +0x38
    s32       r;             // +0x3c
    s32       g;             // +0x40
    s32       b;             // +0x44
    s32       a;             // +0x48
    s32       m_nSpeed;      // +0x4c
    s32       m_nFlags;      // +0x50
};

struct C_TEBeamEntPointW8 : C_TEBeamBaseW8
{
    u8        pad_54[0x04];
    s32       m_nStartEntity; // +0x58
    s32       m_nEndEntity;   // +0x5c
    VectorBW8 m_vecStart;     // +0x60
    VectorBW8 m_vecEnd;       // +0x6c
};

struct C_TEBeamEntsW8 : C_TEBeamBaseW8
{
    u8  pad_54[0x04];
    s32 m_nStartEntity; // +0x58
    s32 m_nEndEntity;   // +0x5c
};

struct C_TEBeamPointsW8 : C_TEBeamBaseW8
{
    u8        pad_54[0x04];
    VectorBW8 m_vecStart; // +0x58
    VectorBW8 m_vecEnd;   // +0x64
};

struct C_TEBeamRingPointW8 : C_TEBeamBaseW8
{
    u8        pad_54[0x04];
    VectorBW8 m_vecCenter;     // +0x58
    float     m_flStartRadius; // +0x64
    float     m_flEndRadius;   // +0x68
};

struct BeamInfoW8
{
    s32       m_nType;         // +0x00
    u8        pad_04[0x20];
    VectorBW8 m_vecStart;      // +0x24
    VectorBW8 m_vecEnd;        // +0x30
    s32       m_nModelIndex;   // +0x3c
    s32       m_nHaloIndex;    // +0x40
    u64       m_pZero44;       // +0x44 -> wait align
};

// Exact unaligned 0x9c layout used by CViewRenderBeams
#pragma pack(push, 4)
struct BeamInfoExactW8
{
    s32       m_nType;         // +0x00
    u8        pad_04[0x20];
    VectorBW8 m_vecStart;      // +0x24
    VectorBW8 m_vecEnd;        // +0x30
    s32       m_nModelIndex;   // +0x3c
    const void* m_pModel;      // +0x40
    s32       m_nHaloIndex;    // +0x48
    u8        pad_4c[0x04];
    const void* m_pHalo;       // +0x50
    float     m_flHaloScale;   // +0x58
    float     m_flLife;        // +0x5c
    float     m_flWidth;       // +0x60
    float     m_flEndWidth;    // +0x64
    float     m_flFadeLength;  // +0x68
    float     m_flAmplitude;   // +0x6c
    float     m_flBrightness;  // +0x70
    float     m_flSpeed;       // +0x74
    s32       m_nStartFrame;   // +0x78
    float     m_flFrameRate;   // +0x7c
    float     m_flRed;         // +0x80
    float     m_flGreen;       // +0x84
    float     m_flBlue;        // +0x88
    u8        m_bRenderable;   // +0x8c
    u8        pad_8d[0x03];
    s32       m_nSegments;     // +0x90
    s32       m_nFlags;        // +0x94
    VectorBW8 m_vecCenter;     // +0x98
    float     m_flStartRadius; // +0xa4
    float     m_flEndRadius;   // +0xa8
};
#pragma pack(pop)

struct IViewRenderBeamsVtblBW8
{
    u8 pad_00[0x38];
    void (*CreateBeamEnts)(
        void* pThis, s32 startEnt, s32 endEnt, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float speed, float a,
        s32 flags, float frameRate, float r, float g, float b, s32 extra); // +0x38
    u8 pad_40[0x08];
    void (*CreateBeamEntPoint)(
        void* pThis, s32 startEnt, const VectorBW8* end, s32 endEnt,
        const VectorBW8* pStart, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float speed, float a,
        s32 flags, float frameRate, float r, float g, float b); // +0x48
    u8 pad_50[0x08];
    void (*CreateBeamPoints)(
        void* pThis, const VectorBW8* start, const VectorBW8* end,
        s32 modelIndex, s32 haloIndex, float startFrame, float life,
        float width, float endWidth, float fadeLength, float amplitude,
        float speed, float a, s32 flags, float frameRate,
        float r, float g, float b); // +0x58
    void (*CreateBeamInfo60)(void* pThis, BeamInfoExactW8* pInfo); // +0x60
    void (*CreateBeamRing)(
        void* pThis, s32 startEnt, s32 endEnt, s32 modelIndex, s32 haloIndex,
        float startFrame, float life, float width, float endWidth,
        float fadeLength, float amplitude, float speed, float a,
        s32 flags, float frameRate, float r, float g, float b, s32 extra); // +0x68
    u8 pad_70[0x08];
    void (*CreateBeamRingPoint)(
        void* pThis, const VectorBW8* center, float startRadius, float endRadius,
        s32 modelIndex, s32 haloIndex, float startFrame, float life,
        float width, float endWidth, float fadeLength, float amplitude,
        float speed, float a, s32 flags, float frameRate,
        float r, float g, float b, s32 extra); // +0x78
    void (*CreateBeamInfo80)(void* pThis, BeamInfoExactW8* pInfo); // +0x80
    u8 pad_88[0x08];
    void (*CreateBeamInfo90)(void* pThis, BeamInfoExactW8* pInfo); // +0x90
};

struct IViewRenderBeamsBW8
{
    IViewRenderBeamsVtblBW8* vtbl;
};

struct BeamSrcCopyW8
{
    u8        pad_00[0x24];
    VectorBW8 m_vecStart;  // +0x24
    VectorBW8 m_vecEnd;    // +0x30
    u8        pad_3c[0x3c];
    s32       m_nFrameRate;// +0x78
    s32       m_nSegments; // +0x7c
    VectorBW8 m_vecColor;  // +0x80
    u8        pad_8c[0x08];
    s32       m_nFlags;    // +0x94
};

struct BeamDstCopyW8
{
    u8        pad_00[0x54];
    s32       m_nFlags;     // +0x54
    u8        pad_58[0x04];
    VectorBW8 m_vecStart;   // +0x5c
    VectorBW8 m_vecEnd;     // +0x68
    u8        pad_74[0x60];
    VectorBW8 m_vecDelta;   // +0xd4
    u8        pad_e0[0x20];
    VectorBW8 m_vecColor;   // +0x100
    u8        pad_10c[0x08];
    s32       m_nSegments;  // +0x114
    float     m_flFrameRate;// +0x118
};

extern "C"
{
    extern IViewRenderBeamsBW8 g_pViewRenderBeamsBW8;
}

extern "C" {

// @decomp va=0x1406d0690 symbol=CTEBeamEntPoint_CreateW8 status=cleaned name=C_TEBeamEntPoint::vfunc_9 subsys=client_entities
void CTEBeamEntPoint_CreateW8(const C_TEBeamEntPointW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamEntPoint(
        &g_pViewRenderBeamsBW8,
        pThis->m_nStartEntity,
        &pThis->m_vecStart,
        pThis->m_nEndEntity,
        &pThis->m_vecEnd,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b));
}

// @decomp va=0x1406d0ae0 symbol=CTEBeamEnts_CreateW8 status=cleaned name=C_TEBeamEnts::vfunc_9 subsys=client_entities
void CTEBeamEnts_CreateW8(const C_TEBeamEntsW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamEnts(
        &g_pViewRenderBeamsBW8,
        pThis->m_nStartEntity,
        pThis->m_nEndEntity,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b),
        -1);
}

// @decomp va=0x1406d0cd0 symbol=CTEBeamLaser_CreateW8 status=cleaned name=C_TEBeamLaser::vfunc_9 subsys=client_entities
void CTEBeamLaser_CreateW8(const C_TEBeamEntsW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamEnts(
        &g_pViewRenderBeamsBW8,
        pThis->m_nStartEntity,
        pThis->m_nEndEntity,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b),
        8);
}

// @decomp va=0x1406d0e40 symbol=CTEBeamPoints_CreateW8 status=cleaned name=C_TEBeamPoints::vfunc_9 subsys=client_entities
void CTEBeamPoints_CreateW8(const C_TEBeamPointsW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamPoints(
        &g_pViewRenderBeamsBW8,
        &pThis->m_vecStart,
        &pThis->m_vecEnd,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b));
}

// @decomp va=0x1406d0f70 symbol=CTEBeamRing_CreateW8 status=cleaned name=C_TEBeamRing::vfunc_9 subsys=client_entities
void CTEBeamRing_CreateW8(const C_TEBeamEntsW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamRing(
        &g_pViewRenderBeamsBW8,
        pThis->m_nStartEntity,
        pThis->m_nEndEntity,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b),
        pThis->m_nFlags);
}

// @decomp va=0x1406d10a0 symbol=CTEBeamRingPoint_CreateW8 status=cleaned name=C_TEBeamRingPoint::vfunc_9 subsys=client_entities
void CTEBeamRingPoint_CreateW8(const C_TEBeamRingPointW8* pThis)
{
    g_pViewRenderBeamsBW8.vtbl->CreateBeamRingPoint(
        &g_pViewRenderBeamsBW8,
        &pThis->m_vecCenter,
        pThis->m_flStartRadius,
        pThis->m_flEndRadius,
        pThis->m_nModelIndex,
        pThis->m_nHaloIndex,
        0.0f,
        pThis->m_flLife,
        pThis->m_flWidth,
        pThis->m_flEndWidth,
        static_cast<float>(pThis->m_nFadeLength),
        pThis->m_flAmplitude,
        static_cast<float>(pThis->a),
        static_cast<float>(pThis->m_nSpeed * 0.1),
        pThis->m_nStartFrame,
        static_cast<float>(pThis->m_nFrameRate * 0.1),
        static_cast<float>(pThis->r),
        static_cast<float>(pThis->g),
        static_cast<float>(pThis->b),
        pThis->m_nFlags);
}

// @decomp va=0x14076ae90 symbol=CViewRenderBeams_CreatePointsW8 status=cleaned name=CViewRenderBeams::vfunc_11 subsys=client_entities
void CViewRenderBeams_CreatePointsW8(
    IViewRenderBeamsBW8* pThis, const VectorBW8* pStart, const VectorBW8* pEnd,
    s32 nModelIndex, s32 nHaloIndex, float flHaloScale, float flLife,
    float flWidth, float flEndWidth, float flFadeLength, float flAmplitude,
    float flBrightness, float flSpeed, s32 nStartFrame, float flFrameRate,
    float r, float g, float b)
{
    BeamInfoExactW8 info;
    info.m_nType = 0;
    info.m_pModel = 0;
    info.m_pHalo = 0;
    info.m_nFlags = 0;
    info.m_vecStart.x = pStart->x;
    info.m_vecStart.y = pStart->y;
    info.m_vecStart.z = pStart->z;
    info.m_vecEnd.x = pEnd->x;
    info.m_vecEnd.y = pEnd->y;
    info.m_vecEnd.z = pEnd->z;
    info.m_nHaloIndex = nHaloIndex;
    info.m_flHaloScale = flHaloScale;
    info.m_flLife = flLife;
    info.m_flWidth = flWidth;
    info.m_flEndWidth = flEndWidth;
    info.m_flFadeLength = flFadeLength;
    info.m_flAmplitude = flAmplitude;
    info.m_flBrightness = flBrightness;
    info.m_flSpeed = flSpeed;
    info.m_nStartFrame = nStartFrame;
    info.m_flFrameRate = flFrameRate;
    info.m_flRed = r;
    info.m_flGreen = g;
    info.m_flBlue = b;
    info.m_nSegments = -1;
    info.m_bRenderable = 1;
    info.m_nModelIndex = nModelIndex;
    pThis->vtbl->CreateBeamInfo60(pThis, &info);
}

// @decomp va=0x14076b0c0 symbol=CViewRenderBeams_CreateRingPointW8 status=cleaned name=CViewRenderBeams::vfunc_17 subsys=client_entities
void CViewRenderBeams_CreateRingPointW8(
    IViewRenderBeamsBW8* pThis, s32 nType, const VectorBW8* pStart, const VectorBW8* pEnd,
    s32 nModelIndex, s32 nHaloIndex, float flHaloScale, float flLife,
    float flWidth, float flEndWidth, float flFadeLength, float flAmplitude,
    float flBrightness, float flSpeed, s32 nStartFrame, float flFrameRate,
    float r, float g, float b)
{
    BeamInfoExactW8 info;
    info.m_nType = nType;
    info.m_pModel = 0;
    info.m_pHalo = 0;
    info.m_nFlags = 0;
    info.m_vecStart.x = pStart->x;
    info.m_vecStart.y = pStart->y;
    info.m_vecStart.z = pStart->z;
    info.m_vecEnd.x = pEnd->x;
    info.m_vecEnd.y = pEnd->y;
    info.m_vecEnd.z = pEnd->z;
    info.m_nModelIndex = nModelIndex;
    info.m_nHaloIndex = nHaloIndex;
    info.m_flHaloScale = flHaloScale;
    info.m_flLife = flLife;
    info.m_flWidth = flWidth;
    info.m_flEndWidth = flEndWidth;
    info.m_flFadeLength = flFadeLength;
    info.m_flAmplitude = flAmplitude;
    info.m_flBrightness = flBrightness;
    info.m_flSpeed = flSpeed;
    info.m_nStartFrame = nStartFrame;
    info.m_flFrameRate = flFrameRate;
    info.m_flRed = r;
    info.m_flGreen = g;
    info.m_flBlue = b;
    info.m_nSegments = -1;
    info.m_bRenderable = 1;
    pThis->vtbl->CreateBeamInfo90(pThis, &info);
}

// @decomp va=0x14076b4b0 symbol=CViewRenderBeams_CreateRingW8 status=cleaned name=CViewRenderBeams::vfunc_15 subsys=client_entities
void CViewRenderBeams_CreateRingW8(
    IViewRenderBeamsBW8* pThis, const VectorBW8* pCenter, float flStartRadius, float flEndRadius,
    s32 nModelIndex, s32 nHaloIndex, float flHaloScale, float flLife,
    float flWidth, float flEndWidth, float flFadeLength, float flAmplitude,
    float flBrightness, float flSpeed, s32 nStartFrame, float flFrameRate,
    float r, float g, float b, s32 nFlags)
{
    BeamInfoExactW8 info;
    info.m_nType = 0;
    info.m_pModel = 0;
    info.m_pHalo = 0;
    info.m_nModelIndex = nModelIndex;
    info.m_nHaloIndex = nHaloIndex;
    info.m_flHaloScale = flHaloScale;
    info.m_flLife = flLife;
    info.m_flWidth = flWidth;
    info.m_flEndWidth = flEndWidth;
    info.m_flFadeLength = flFadeLength;
    info.m_flAmplitude = flAmplitude;
    info.m_flBrightness = flBrightness;
    info.m_flSpeed = flSpeed;
    info.m_nStartFrame = nStartFrame;
    info.m_flFrameRate = flFrameRate;
    info.m_flRed = r;
    info.m_flGreen = g;
    info.m_flBlue = b;
    info.m_vecCenter.x = pCenter->x;
    info.m_vecCenter.y = pCenter->y;
    info.m_vecCenter.z = pCenter->z;
    info.m_flStartRadius = flStartRadius;
    info.m_flEndRadius = flEndRadius;
    info.m_nSegments = -1;
    info.m_bRenderable = 1;
    info.m_nFlags = nFlags;
    pThis->vtbl->CreateBeamInfo80(pThis, &info);
}

// @decomp va=0x14076d3d0 symbol=CViewRenderBeams_CopyBeamInfoW8 status=cleaned name=CViewRenderBeams::vfunc_22 subsys=client_entities
void CViewRenderBeams_CopyBeamInfoW8(void* /*pThis*/, BeamDstCopyW8* pDst, const BeamSrcCopyW8* pSrc)
{
    pDst->m_vecStart.x = pSrc->m_vecStart.x;
    pDst->m_vecStart.y = pSrc->m_vecStart.y;
    pDst->m_vecStart.z = pSrc->m_vecStart.z;
    pDst->m_vecEnd.x = pSrc->m_vecEnd.x;
    pDst->m_vecEnd.y = pSrc->m_vecEnd.y;
    pDst->m_vecEnd.z = pSrc->m_vecEnd.z;
    float dz = pSrc->m_vecEnd.z - pSrc->m_vecStart.z;
    float dx = pSrc->m_vecEnd.x - pSrc->m_vecStart.x;
    float dy = pSrc->m_vecEnd.y - pSrc->m_vecStart.y;
    pDst->m_vecDelta.z = dz;
    pDst->m_vecDelta.x = dx;
    pDst->m_vecDelta.y = dy;
    pDst->m_flFrameRate = static_cast<float>(pSrc->m_nFrameRate);
    pDst->m_nSegments = pSrc->m_nSegments;
    pDst->m_nFlags |= pSrc->m_nFlags;
    pDst->m_vecColor.x = pSrc->m_vecColor.x;
    pDst->m_vecColor.y = pSrc->m_vecColor.y;
    pDst->m_vecColor.z = pSrc->m_vecColor.z;
}

} // extern "C"
