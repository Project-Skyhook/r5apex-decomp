// Client beam tempents, material proxies, sine easings, and kick accumulation.
#include "tier0/platform.h"
#include "mathlib/sincos_simd.h"
#include <math.h>
#include <float.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// ===========================================================================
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

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine CViewRenderBeams methods (batch 2)
// ---------------------------------------------------------------------------

struct IMemAlloc_B2W8;
struct IMemAllocVtbl_B2W8
{
    u8   pad_00[0x28];
    void (*Free)(IMemAlloc_B2W8* pThis, void* pMem); // +0x28
};
struct IMemAlloc_B2W8
{
    IMemAllocVtbl_B2W8* vtbl;
};

extern "C" IMemAlloc_B2W8* CreateGlobalMemAlloc();
static IMemAlloc_B2W8* g_pMemAlloc;

struct Vec3B2W8
{
    float x, y, z;
};

struct BeamGlobalsB2W8
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct BeamTrailPoolB2W8
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10
    s32   m_nSize;            // +0x18
};

struct BeamBaseVtblB2W8
{
    u8   pad_00[0x08];
    void (*Destroy)(void* pThis, s32 bFree); // +0x08
};

struct BeamObjB2W8
{
    BeamBaseVtblB2W8* vtbl;       // +0x00
    u8    pad_08[0x10];
    u16   m_hRender;              // +0x18
    u16   pad_1a;
    u32   pad_1c;
    u64   m_u20;                  // +0x20
    u64   m_u28;                  // +0x28
    u64   m_u30;                  // +0x30
    u64   m_u38;                  // +0x38
    u8    pad_40[0x08];
    BeamObjB2W8* m_pNextFree;     // +0x48
    u64   m_u50;                  // +0x50
    s32   m_nFlags;               // +0x54
    u32   pad_58;
    Vec3B2W8 m_vecStart;          // +0x5c
    Vec3B2W8 m_vecEnd;            // +0x68
    u8    pad_74[0x54];
    Vec3B2W8 m_vecDelta;          // +0xc8
    u8    pad_d4[0x10];
    float m_flDie;                // +0xe4
    float m_flLife;               // +0xe8
    float m_flWidth;              // +0xec
    float m_flEndWidth;           // +0xf0
    float m_flFadeLength;         // +0xf4
    float m_flAmplitude;          // +0xf8
    float m_flStartFrame;         // +0xfc
    float m_flRed;                // +0x100
    float m_flGreen;              // +0x104
    float m_flBlue;               // +0x108
    float m_flBrightness;         // +0x10c
    float m_flSpeed;              // +0x110
    float m_flFrameRate;          // +0x114
    float m_flFrame;              // +0x118
    s32   m_nSegments;            // +0x11c
    s32   m_nAttachCount;         // +0x120
    u8    pad_124[0x24];
    const void* m_pModel;         // +0x148 (Wait: +0x148 is s32 m_nModelIndex? Check!)
    u8    pad_14c[0x24];
    s32   m_nModelIndex;          // +0x170
    s32   m_nHaloIndex;           // +0x174
    float m_flHaloScale;          // +0x178
    s32   m_nFrameCount;          // +0x17c
    u8    pad_180[0x1f8];
    u64   m_u388;                 // +0x388
    u8    pad_390[0x08];
    u8    m_b398;                 // +0x398
    u8    pad_399[0x03];
    float m_fl39C;                // +0x39c
};

struct BeamObjSetupB2W8
{
    u8       pad_00[0x50];
    s32      m_nType;         // +0x50
    s32      m_nFlags;        // +0x54
    u32      pad_58;
    Vec3B2W8 m_vecStart;      // +0x5c
    Vec3B2W8 m_vecEnd;        // +0x68
    u8       pad_74[0x5c];
    Vec3B2W8 m_vecDelta;      // +0xd0
    float    m_flStartTime;   // +0xdc -> wait check exact off!
    float    m_flPadE0;       // +0xe0
    float    m_flDie;         // +0xe4
    float    m_flLife;        // +0xe8
    float    m_flWidth;       // +0xec
    float    m_flEndWidth;    // +0xf0
    float    m_flFadeLength;  // +0xf4
    float    m_flAmplitude;   // +0xf8
    float    m_flSpeed;       // +0xfc
    float    m_flRed;         // +0x100
    float    m_flGreen;       // +0x104
    float    m_flBlue;        // +0x108
    float    m_flBrightness;  // +0x10c
    float    m_flSpeed2;      // +0x110
    float    m_flFrameRate;   // +0x114
    float    m_flFrame;       // +0x118
    s32      m_nSegments;     // +0x11c
    s32      m_nAttachCount;  // +0x120
    u8       pad_124[0x24];
    s32      m_nModelIndex;   // +0x148
    u8       pad_14c[0x24];
    s32      m_nModelIdx170;  // +0x170
    s32      m_nHaloIdx174;   // +0x174
    float    m_flHaloScale;   // +0x178
    s32      m_nFrameCount;   // +0x17c
};

#pragma pack(push, 4)
struct BeamInfoB2W8
{
    s32         m_nType;         // +0x00
    u32         pad_04;
    void*       m_pStartEnt;     // +0x08
    s32         m_nStartAttach;  // +0x10
    void*       m_pEndEnt;       // +0x14
    s32         m_nEndAttach;    // +0x1c -> WAIT check 0x20!
};

struct BeamInfoFullB2W8
{
    s32         m_nType;         // +0x00
    u32         pad_04;
    void*       m_pStartEnt;     // +0x08
    s32         m_nStartAttach;  // +0x10
    u32         pad_14;
    void*       m_pEndEnt;       // +0x18
    s32         m_nEndAttach;    // +0x20
    Vec3B2W8    m_vecStart;      // +0x24
    Vec3B2W8    m_vecEnd;        // +0x30
    s32         m_nModelIndex;   // +0x3c
    const void* m_pModel;        // +0x40
    s32         m_nHaloIndex;    // +0x48
    u32         pad_4c;
    const void* m_pHalo;         // +0x50
    float       m_flHaloScale;   // +0x58
    float       m_flLife;        // +0x5c
    float       m_flWidth;       // +0x60
    float       m_flEndWidth;    // +0x64
    float       m_flFadeLength;  // +0x68
    float       m_flAmplitude;   // +0x6c
    float       m_flBrightness;  // +0x70
    float       m_flSpeed;       // +0x74
    s32         m_nStartFrame;   // +0x78
    float       m_flFrameRate;   // +0x7c
    float       m_flRed;         // +0x80
    float       m_flGreen;       // +0x84
    float       m_flBlue;        // +0x88
    u8          m_bRenderable;   // +0x8c
    u8          pad_8d[0x03];
    s32         m_nSegments;     // +0x90
    s32         m_nFlags;        // +0x94
    Vec3B2W8    m_vecCenter;     // +0x98
    float       m_flStartRadius; // +0xa4
    float       m_flEndRadius;   // +0xa8
};
#pragma pack(pop)

struct EntSlotB2W8
{
    u8    pad_00[0x08];
    void* m_pEnt; // +0x08
    u8    pad_10[0x10];
};

struct EntObjVtblB2W8
{
    u8    pad_00[0x30];
    void* (*GetClientEntity)(void* pThis); // +0x30
};

struct EntObjB2W8
{
    EntObjVtblB2W8* vtbl;
};

struct ModelInfoVtblB2W8
{
    u8  pad_00[0x58];
    s32 (*GetModelFrameCount)(void* pThis, const void* pModel); // +0x58
};

struct ModelInfoB2W8
{
    ModelInfoVtblB2W8* vtbl;
};

struct CViewRenderBeamsB2W8;
struct CViewRenderBeamsVtblB2W8
{
    u8 pad_00[0x40];
    void* (*CreateBeamEntPoint)(void* pThis, BeamInfoFullB2W8* pInfo); // +0x40
    u8 pad_48[0x28];
    void* (*CreateBeamEnts)(void* pThis, BeamInfoFullB2W8* pInfo);     // +0x70
    u8 pad_78[0x28];
    void* (*CreateBeamRing)(void* pThis, BeamInfoFullB2W8* pInfo);     // +0xa0
};

struct CViewRenderBeamsB2W8
{
    CViewRenderBeamsVtblB2W8* vtbl;
    u8              pad_08[0x08];
    BeamObjB2W8*    m_pFreeBeams;    // +0x10
    s32             m_nFreeCount;    // +0x18
    u32             pad_1c;
    BeamTrailPoolB2W8 m_TrailPool;   // +0x20
};

extern "C"
{
    extern BeamGlobalsB2W8* g_pGlobals_B2W8;
    extern ModelInfoB2W8*   g_pModelInfo_B2W8;
    extern EntSlotB2W8      g_EntSlots_B2W8[];
    extern Vec3B2W8         g_vecOrigin_B2W8;

    void Beam_Cleanup_76BA10(void* pSub);
    void Beam_RemoveHandle_5C8910(void* pThis, u16 h);
    void Beam_ReleaseHandle_5C8870(void* pThis, u16 h);
    BeamObjSetupB2W8* Beam_Alloc_76A5E0(CViewRenderBeamsB2W8* pThis);
    void Beam_SetAttachment_76BAC0(CViewRenderBeamsB2W8* pThis, BeamObjSetupB2W8* pBeam, void* pEnt, s32 nAttach, void* pNull);
}

extern "C" {

// @decomp va=0x14076a070 symbol=CViewRenderBeams_vfunc1_W8 status=cleaned name=CViewRenderBeams::vfunc_1 subsys=client_entities
void CViewRenderBeams_vfunc1_W8(CViewRenderBeamsB2W8* pThis)
{
    void* pMem = pThis->m_TrailPool.m_pMemory;
    if (pMem)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->vtbl->Free(g_pMemAlloc, pMem);
        pThis->m_TrailPool.m_nAllocationCount = 0;
        pThis->m_TrailPool.m_pMemory = nullptr;
        pThis->m_TrailPool.m_nGrowSize = 0;
        pThis->m_TrailPool.m_nSize = 0;
    }
}

} // extern "C"

// ===========================================================================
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

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client shadow bounds, AABB, and easing math helpers
// ---------------------------------------------------------------------------

struct Vec3GW8
{
    float x, y, z;
};

struct VMatrixGW8
{
    float m[4][4];
};

struct ShadowMgrEntryGW8
{
    u8 pad_00[0x140];
};

struct ShadowMgrPoolGW8
{
    u8                pad_00[0x70];
    ShadowMgrEntryGW8 entries[1]; // +0x70, stride 0x140
};

struct CClientShadowMgrGW8
{
    u8                pad_00[0x1d0];
    ShadowMgrPoolGW8* m_pPool; // +0x1d0
};

struct OrientedCapsuleGW8
{
    Vec3GW8 m_vecOrigin; // +0x00
    Vec3GW8 m_vecAngles; // +0x0c
    float   m_flRadius;  // +0x18
    u32     pad_1c;
    float   m_flMax;     // +0x20
    float   m_flMin;     // +0x24
};

extern "C"
{
    void ShadowMgr_GetProjMatrix(const ShadowMgrEntryGW8* pEntry, VMatrixGW8* pOut);
    void Vector3DMultiplyPositionProjective_W8(const VMatrixGW8* pMat, const Vec3GW8* pIn, Vec3GW8* pOut);
    void AngleVectors_RightUp(const Vec3GW8* pAng, Vec3GW8* pRight, Vec3GW8* pUp);
}

static __forceinline void UpdateBoundsGW8(const Vec3GW8& pt, Vec3GW8* pMins, Vec3GW8* pMaxs)
{
    pMins->x = pMins->x < pt.x ? pMins->x : pt.x;
    pMins->y = pMins->y < pt.y ? pMins->y : pt.y;
    pMins->z = pMins->z < pt.z ? pMins->z : pt.z;
    pMaxs->x = pMaxs->x > pt.x ? pMaxs->x : pt.x;
    pMaxs->y = pMaxs->y > pt.y ? pMaxs->y : pt.y;
    pMaxs->z = pMaxs->z > pt.z ? pMaxs->z : pt.z;
}

static __forceinline float FastCosfVecGW8(float x)
{
    return _mm_cvtss_f32(SinCosRadiansSIMD(x));
}

static __forceinline float FastSinfVecGW8(float x)
{
    __m128 sc = SinCosRadiansSIMD(x);
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

extern "C" {

// @decomp va=0x1406b5640 symbol=EaseInSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_7 subsys=client_entities
float EaseInSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastCosfVecGW8((flTime / flDuration) * 1.5707963705062866f);
    return (flDelta - flDelta * k) + flStart;
}

// @decomp va=0x1406b5760 symbol=EaseOutSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_8 subsys=client_entities
float EaseOutSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastSinfVecGW8((flTime / flDuration) * 1.5707963705062866f);
    return k * flDelta + flStart;
}

// @decomp va=0x1406b5870 symbol=EaseInOutSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_9 subsys=client_entities
float EaseInOutSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastCosfVecGW8((flTime / flDuration) * 3.1415927410125732f) - 1.0f;
    return flStart - (flDelta * 0.5f) * k;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client view-kick / punch smoothstep accumulators (8 entries)
// ---------------------------------------------------------------------------

struct Vec3KW8
{
    float x, y, z;
};

struct ConVarIntKW8
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct ConVarFltKW8
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct IViewStateKW8;
struct IViewStateVtblKW8
{
    u8   pad_00[0x7b0];
    bool (*IsDisabled)(IViewStateKW8* pThis); // +0x7b0
    u8   pad_7b8[0x50];
    bool (*IsActive)(IViewStateKW8* pThis);   // +0x808
};
struct IViewStateKW8
{
    IViewStateVtblKW8* vtbl;
};

struct KickEntryKW8
{
    Vec3KW8 m_vecA;    // +0x00 (+0x3598)
    float   m_flB;     // +0x0c (+0x35a4)
    u8      pad_10[0x10];
    float   m_flC;     // +0x20 (+0x35b8)
    float   m_flD;     // +0x24 (+0x35bc)
    u8      pad_28[0x64];
    float   m_flTime;  // +0x8c (+0x3624)
    u8      pad_90[0x08];
};

struct KickOwnerKW8
{
    u8           pad_00[0x3598];
    KickEntryKW8 m_Entries[8]; // +0x3598, stride 0x98
};

extern "C"
{
    extern ConVarIntKW8*  g_pKickEnableA_1422C12D8;
    extern ConVarIntKW8*  g_pKickEnableB_1418095A8;
    extern IViewStateKW8* g_pViewState_14D415040;
    extern ConVarFltKW8*  g_pKickDur_1422B6948;
}

static __forceinline float MaxZeroKW8(float dt)
{
    __m128 a = _mm_set_ss(dt);
    __m128 b = _mm_set_ss(0.0f);
    return _mm_cvtss_f32(_mm_max_ss(a, b));
}

static __forceinline float SmoothStepInvKW8(float dt, float dur)
{
    float u = 1.0f - MaxZeroKW8(dt) / dur;
    float w = 3.0f - 2.0f * u;
    return w * (u * u);
}

static __forceinline float SmoothStepInv4KW8(float dt)
{
    float u = 1.0f - MaxZeroKW8(dt) * 4.0f;
    float w = 3.0f - 2.0f * u;
    return w * (u * u);
}

extern "C" {

#pragma float_control(precise, on, push)
// @decomp va=0x140679b10 symbol=AccumKickScalar_140679B10 status=cleaned name=AccumKickScalar subsys=client_entities
DECOMP_NOINLINE float AccumKickScalar_140679B10(KickOwnerKW8* pThis, float flCurTime)
{
    float total = 0.0f;
    if (g_pKickEnableA_1422C12D8->m_nVal && g_pKickEnableB_1418095A8->m_nVal &&
        !g_pViewState_14D415040->vtbl->IsDisabled(g_pViewState_14D415040) &&
        g_pViewState_14D415040->vtbl->IsActive(g_pViewState_14D415040))
    {
        for (s32 i = 0; i < 8; ++i)
        {
            float dt = flCurTime - pThis->m_Entries[i].m_flTime;
            if (!(dt >= 0.25f))
            {
                float w = SmoothStepInv4KW8(dt);
                total += w * pThis->m_Entries[i].m_flB;
            }
        }
        return total;
    }
    return 0.0f;
}
#pragma float_control(pop)

// @decomp va=0x140679680 symbol=AccumKickVec_679680 status=cleaned name=sub_140679680 subsys=client_entities
void AccumKickVec_679680(KickOwnerKW8* pThis, Vec3KW8* pOut, float flCurTime)
{
    if (!g_pKickEnableA_1422C12D8->m_nVal || !g_pKickEnableB_1418095A8->m_nVal)
        return;
    if (g_pViewState_14D415040->vtbl->IsDisabled(g_pViewState_14D415040))
        return;
    if (!g_pViewState_14D415040->vtbl->IsActive(g_pViewState_14D415040))
        return;

    float flDur = g_pKickDur_1422B6948->m_flVal;
    for (s32 i = 0; i < 8; ++i)
    {
        float dt = flCurTime - pThis->m_Entries[i].m_flTime;
        if (dt < flDur)
        {
            float w = SmoothStepInvKW8(dt, flDur);
            Vec3KW8 v;
            v.z = pThis->m_Entries[i].m_vecA.z * w;
            v.y = pThis->m_Entries[i].m_vecA.y * w;
            v.x = pThis->m_Entries[i].m_vecA.x * w;
            pOut->x += v.x;
            pOut->y += v.y;
            pOut->z += v.z;
        }
    }
}

// @decomp va=0x14067a1c0 symbol=AccumKickPair_67A1C0 status=cleaned name=sub_14067a1c0 subsys=client_entities
void AccumKickPair_67A1C0(KickOwnerKW8* pThis, float* pOutC, float* pOutD, float flCurTime)
{
    if (!g_pKickEnableA_1422C12D8->m_nVal || !g_pKickEnableB_1418095A8->m_nVal)
        return;
    if (g_pViewState_14D415040->vtbl->IsDisabled(g_pViewState_14D415040))
        return;
    if (!g_pViewState_14D415040->vtbl->IsActive(g_pViewState_14D415040))
        return;

    float flDur = g_pKickDur_1422B6948->m_flVal;
    for (s32 i = 0; i < 8; ++i)
    {
        float dt = flCurTime - pThis->m_Entries[i].m_flTime;
        if (dt < flDur)
        {
            float w = SmoothStepInvKW8(dt, flDur);
            *pOutC += pThis->m_Entries[i].m_flC * w;
            *pOutD += pThis->m_Entries[i].m_flD * w;
        }
    }
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client material proxies, HUD fonts, bitmap controls, and ropes
// ---------------------------------------------------------------------------

class IKeyValues
{
public:
    virtual void v0() = 0;
};

struct Color32
{
    u8 r, g, b, a;
};

struct IMaterialVarStub
{
    u8 pad[0x18];
};

class IMaterialStub
{
public:
    u8 pad[8];
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual s16 FindVarIndex(const char* pVarName, u32 expectedType, int bComplain) = 0; // +0x318
};

class ISchemeStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual u32 GetFont(const char* fontName, bool proportional) = 0; // +0x18
};

class ISchemeManagerStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual u32 GetScheme(const char* tag) = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual ISchemeStub* GetIScheme(u32 scheme) = 0; // +0x48
};

class IMatSystemSurfaceStub
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual int DrawGetTextureId(const char* filename) = 0; // +0x130
    virtual void vf138() = 0;
    virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual int CreateNewTextureID(bool procedural) = 0; // +0x1a0
};

class CFooterBitmapButtonStub
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void vf2e0() = 0;
    virtual Color32 GetSchemeColor(const char* keyName, ISchemeStub* pScheme) = 0; // +0x2e8

    u8 pad_008[0x463];
    Color32 m_BorderColor;          // +0x46b
    Color32 m_BorderArmedColor;     // +0x46f
    Color32 m_BorderDepressedColor; // +0x473
    u8 pad_477[1];
    int m_nTextureDefault;          // +0x478
    int m_nTextureArmed;            // +0x47c
    int m_nTextureDepressed;        // +0x480
};

class CBitmapButtonStub
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    u8 pad_008[0x460];
    u8 m_Image[4][0x58];            // +0x468
    bool m_bImageLoaded[4];         // +0x5c8
};

struct CResultProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;
    u8 pad_10[0x10];
    IMaterialVarStub m_Min; // +0x20 (noise)
    IMaterialVarStub m_Max; // +0x38 (noise)
};

struct CFunctionProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;
    u8 pad_10[0x20];
    IMaterialVarStub m_Min; // +0x30
    IMaterialVarStub m_Max; // +0x48
};

struct CWaterLODMaterialProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nCheapWaterStartDistanceVar;  // +0x10
    s16 m_nCheapWaterEndDistanceVar;    // +0x12
};

struct CEnginePostMaterialProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;               // +0x08
    u16 m_nAAInternal1Var;                    // +0x10
    u16 m_nAAInternal3Var;                    // +0x12
    u16 m_nBloomEnableVar;                    // +0x14
    u16 m_nBloomAmountVar;                    // +0x16
    u16 m_nColCorrectEnableVar;               // +0x18
    u16 m_nColCorrectNumLookupsVar;           // +0x1a
    u16 m_nColCorrectDefaultWeightVar;        // +0x1c
    u16 m_nColCorrectLookupWeightsVar;        // +0x1e
    u16 m_nLocalContrastVignetteStartVar;     // +0x20
    u16 m_nLocalContrastVignetteEndVar;       // +0x22
    u16 m_nBlurredVignetteEnableVar;          // +0x24
    u16 m_nBlurredVignetteScaleVar;           // +0x26
    u16 m_nDofEnableVar;                      // +0x28
    u16 m_nZNearVar;                          // +0x2a
    u16 m_nFadeToBlackScaleVar;               // +0x2c
    u16 m_nScreenBlurStrengthVar;             // +0x2e
    u16 m_nFadeColorVar;                      // +0x30
    u16 m_nFadeVar;                           // +0x32
};

struct CPupilProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nTextureVar;                  // +0x10
    s16 m_nTextureFrameNumVar;          // +0x12
    s16 m_nLightingVar;                 // +0x14
    u8 pad_16[2];
    IMaterialVarStub m_CloseRate;       // +0x18
    IMaterialVarStub m_OpenRate;        // +0x30
};

struct CHudFontHolder
{
    u8 pad_000[0x4d8];
    u32 m_hFontSecondary;   // +0x4d8
    u32 m_hFontCenterPrint; // +0x4dc
};

struct CMatrixRotateProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nAxisVar;          // +0x20
    u8 pad_22[6];
    IMaterialVarStub m_Angle; // +0x28
};

struct CTextureAtlasProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nFrameSizeVar;     // +0x20
    s16 m_nFrameStartVar;    // +0x22
    s16 m_nFrameCountVar;    // +0x24
};

struct CEntitySonarColorProxy
{
    void* vtbl;
    u8 pad_08[0x18];
    s16 m_nSameTeamColorVar;    // +0x20
    s16 m_nOtherTeamColorVar;   // +0x22
    s16 m_nNeutralTeamColorVar; // +0x24
};

struct CBaseToggleTextureProxy
{
    void* vtbl;
    IMaterialStub* m_pMaterial;         // +0x08
    s16 m_nTextureVar;                  // +0x10
    s16 m_nTextureFrameNumVar;          // +0x12
    bool m_bWrapAnimation;              // +0x14
};

struct CHudCloseCaptionStub
{
    u8 pad_000[0x338];
    u32 m_hFontNormal;      // +0x338
    u32 m_hFontItalic;      // +0x33c
    u32 m_hFontBold;        // +0x340
    u32 m_hFontItalicBold;  // +0x344
};

struct IStringTableClientStub
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual int GetNumStrings() = 0; // +0x20
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0;
    virtual const char* GetString(int stringNumber) = 0; // +0x50
};

class C_RopeKeyframeRenderable
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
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
    virtual void SetRopeRenderPriority(float prio) = 0; // +0x3a0
};

struct C_RopeKeyframeNet
{
    u8 pad_000[0xb38];
    u8 m_RopeFlags;             // +0xb38
    u8 pad_b39[3];
    int m_iRopeMaterialModelIndex; // +0xb3c
    u8 pad_b40[0x28];
    int m_nSegments;            // +0xb68
    u8 pad_b6c[4];
    float m_flCurSlack;         // +0xb70
    float m_flCurSlackSqr;      // +0xb74
    int m_nSubdiv;              // +0xb78
    u8 pad_b7c[0x14];
    float m_flScrollSpeed;      // +0xb90
    u8 pad_b94[4];
    float m_flTextureScale;     // +0xb98
    float m_flScrollFactor;     // +0xb9c
    u8 pad_ba0[0x264];
    int m_nBaseLength;          // +0xe04
    u8 pad_e08[4];
    int m_nTargetSubdiv;        // +0xe0c
    float m_flTargetTexScale;   // +0xe10
    int m_Slack;                // +0xe14
    u8 pad_e18[0xa1];
    u8 m_bDirty;                // +0xeb9
};

struct IParticleSystemStub
{
    virtual void Dispatch(int a, const char* name, bool b, void* pData) = 0;
};

struct CEngineClientStub
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void ClientCmd_Unrestricted(const char* cmd) = 0; // +0xb8
};

struct CClientEntityEntry
{
    void* m_pNetworkable;
    void* m_pOther;
    u8 pad[0x10];
};

class IClientNetworkableStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void* GetBaseEntity() = 0; // +0x30
};

struct CPredictionState
{
    u8 pad_000[0xb9];
    bool m_bInPrediction;           // +0xb9
    u8 pad_ba[2];
    int m_nLastGround;              // +0xbc
    u8 pad_c0[0xc];
    int m_nCommandsPredicted;       // +0xcc
    bool m_bEnginePaused;           // +0xd0
    u8 pad_d1[0xb];
    int m_nPreviousStartFrame;      // +0xdc
};

extern "C" {
extern ISchemeManagerStub* g_pVGuiSchemeManager;
extern IMatSystemSurfaceStub* g_pMatSystemSurface;
extern IStringTableClientStub* g_pMaterialNameTable;
extern CEngineClientStub* g_pEngineClient;
extern char g_szNavEntityName[0x100];
extern CClientEntityEntry g_ClientEntList[1];
extern void* g_pPredictablesList;
extern void* g_pGameGlobals;

bool CFunctionProxy_Init(void* self, IMaterialStub* pMaterial, void* pKeyValues);
bool CResultProxy_Init(void* self, IMaterialStub* pMaterial, void* pKeyValues);
bool CFloatInput_InitFromKeyValues(void* pInput, IMaterialStub* pMaterial, void* pKeyValues, const char* pName, bool bOptional, float flDefault);
bool CResultProxy_InitTyped(void* self, IMaterialStub* pMaterial, void* pKeyValues, int expectedType);
const char* KeyValues_GetString(void* pKeyValues, const char* pKey, const char* pDefault);
int KeyValues_GetInt(void* pKeyValues, const char* pKey, int nDefault);
void* KeyValues_FindKey(void* pKeyValues, const char* pKey, bool bCreate);
void VGuiButton_ApplySettings(void* self, void* pKeyValues);
bool VGuiBitmapButton_LoadImage(void* pImage, void* pVPanel, void* pKeyValues);
void CFooterBitmapButton_BaseApplySchemeSettings(void* self, ISchemeStub* pScheme);
void CBaseEntity_OnDataChanged_Base(void* self, int updateType);
float Rope_ComputeScrollFactor(float flTexScale, float flScrollSpeed);
char* V_strncpy_Bounded(char* pDest, const char* pSrc, int maxLen);
void C_RopeKeyframe_SetMaterialName(void* pRenderable, const char* pName);
int V_stricmp_Client(const char* s1, const char* s2);
char* V_snprintf_Nav(char* buf, const char* fmt, ...);
void C_BaseEntity_ReinitPredictable(void* pEnt, const char* reason);
}

// @decomp va=0x1406f8310 symbol=CHudCloseCaption_CreateFonts status=cleaned name=CHudCloseCaption::CreateFonts subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudCloseCaption_CreateFonts(CHudCloseCaptionStub* self)
{
    ISchemeManagerStub* pMgr = g_pVGuiSchemeManager;
    ISchemeStub* pScheme = pMgr->GetIScheme(pMgr->GetScheme("basemodui_scheme"));
    self->m_hFontNormal = pScheme->GetFont("CloseCaption_Normal", true);
    self->m_hFontBold = pScheme->GetFont("CloseCaption_Bold", true);
    self->m_hFontItalic = pScheme->GetFont("CloseCaption_Italic", true);
    self->m_hFontItalicBold = pScheme->GetFont("CloseCaption_BoldItalic", true);
}

// @decomp va=0x140707b40 symbol=CClampProxy_Init status=cleaned name=CClampProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CClampProxy_Init(CFunctionProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CFunctionProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "min", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "max", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x1407085d0 symbol=CUniformNoiseProxy_Init status=cleaned name=CUniformNoiseProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CUniformNoiseProxy_Init(CResultProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CResultProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "minVal", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "maxVal", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x1407090c0 symbol=CWrapMinMaxProxy_Init status=cleaned name=CWrapMinMaxProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CWrapMinMaxProxy_Init(CFunctionProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    if (!CFunctionProxy_Init(self, pMaterial, pKeyValues))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Min, pMaterial, pKeyValues, "minVal", true, 0.0f))
        return false;
    if (!CFloatInput_InitFromKeyValues(&self->m_Max, pMaterial, pKeyValues, "maxVal", true, 1.0f))
        return false;
    return true;
}

// @decomp va=0x140747950 symbol=CBaseToggleTextureProxy_Init status=cleaned name=CBaseToggleTextureProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CBaseToggleTextureProxy_Init(CBaseToggleTextureProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    const char* pTextureVarName = KeyValues_GetString(pKeyValues, "toggleTextureVar", "");
    if (!pTextureVarName)
        return false;
    self->m_nTextureVar = pMaterial->FindVarIndex(pTextureVarName, 8, 0);
    if (self->m_nTextureVar == -1)
        return false;

    const char* pFrameVarName = KeyValues_GetString(pKeyValues, "toggleTextureFrameNumVar", "");
    if (!pFrameVarName)
        return false;
    self->m_nTextureFrameNumVar = pMaterial->FindVarIndex(pFrameVarName, 0, 0);
    if (self->m_nTextureFrameNumVar == -1)
        return false;

    self->m_bWrapAnimation = KeyValues_GetInt(pKeyValues, "toggleShouldWrap", 1) != 0;
    return true;
}

static void EnsureSurfaceTexture(int* pOut, const char* pszPath)
{
    int texId = g_pMatSystemSurface->DrawGetTextureId(pszPath);
    if (texId == -1)
    {
        texId = g_pMatSystemSurface->CreateNewTextureID(false);
        g_pMatSystemSurface->DrawSetTextureFile(texId, pszPath, 1, false);
    }
    *pOut = texId;
}

static bool InitializeButtonImage(void* pInitData, const char* pSectionName, CBitmapButtonStub* pPanel, void* pImage)
{
    void* pKey = pSectionName ? KeyValues_FindKey(pInitData, pSectionName, false) : pInitData;
    if (!pKey)
        return false;
    return VGuiBitmapButton_LoadImage(pImage, pPanel->GetVPanel(), pKey);
}

// @decomp va=0x1407a1820 symbol=CWaterLODMaterialProxy_Init status=cleaned name=CWaterLODMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CWaterLODMaterialProxy_Init(CWaterLODMaterialProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_nCheapWaterStartDistanceVar = pMaterial->FindVarIndex("$CHEAPWATERSTARTDISTANCE", 1, 0);
    if (self->m_nCheapWaterStartDistanceVar == -1)
        return false;
    self->m_nCheapWaterEndDistanceVar = pMaterial->FindVarIndex("$CHEAPWATERENDDISTANCE", 1, 0);
    if (self->m_nCheapWaterEndDistanceVar == -1)
        return false;
    self->m_pMaterial = pMaterial;
    return true;
}

// @decomp va=0x14092a1a0 symbol=BaseModUI_NavigateToEntity status=cleaned name=BaseModUI::NavigateToEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModUI_NavigateToEntity(void* self, const char* pszEntName)
{
    char szCmd[0x118];
    if (V_stricmp_Client(pszEntName, g_szNavEntityName) == 0)
        return;

    if (g_szNavEntityName[0] != '\0')
    {
        char* pCmd = V_snprintf_Nav(szCmd, "ent_fire %s fireuser2", g_szNavEntityName);
        g_pEngineClient->ClientCmd_Unrestricted(pCmd + 9);
    }

    V_strncpy_Bounded(g_szNavEntityName, pszEntName, sizeof(g_szNavEntityName));
    g_szNavEntityName[sizeof(g_szNavEntityName) - 1] = '\0';

    if (g_szNavEntityName[0] != '\0')
    {
        char* pCmd = V_snprintf_Nav(szCmd, "ent_fire %s fireuser1", g_szNavEntityName);
        g_pEngineClient->ClientCmd_Unrestricted(pCmd + 9);
    }
}

// @decomp va=0x140728530 symbol=CHud_InitFonts status=cleaned name=CHud::InitFonts subsys=client_entities
extern "C" DECOMP_NOINLINE void CHud_InitFonts(CHudFontHolder* self)
{
    u32 hScheme = g_pVGuiSchemeManager->GetScheme("basemodui_scheme");
    ISchemeStub* pScheme = g_pVGuiSchemeManager->GetIScheme(hScheme);
    u32 hFont = pScheme->GetFont("CenterPrintText", true);
    self->m_hFontCenterPrint = hFont;
    if (self->m_hFontSecondary == hFont)
    {
        self->m_hFontSecondary = hFont;
    }
}

// @decomp va=0x14073da90 symbol=CPupilProxy_Init status=cleaned name=CPupilProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPupilProxy_Init(CPupilProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    const char* pTextureVarName = KeyValues_GetString(pKeyValues, "TextureVar", "");
    if (!pTextureVarName)
        return false;
    self->m_nTextureVar = pMaterial->FindVarIndex(pTextureVarName, 8, 0);
    if (self->m_nTextureVar == -1)
        return false;

    const char* pFrameVarName = KeyValues_GetString(pKeyValues, "TextureFrameNumVar", "");
    if (!pFrameVarName)
        return false;
    self->m_nTextureFrameNumVar = pMaterial->FindVarIndex(pFrameVarName, 0, 0);
    if (self->m_nTextureFrameNumVar == -1)
        return false;

    self->m_nLightingVar = pMaterial->FindVarIndex("$lighting", 0, 1);
    if (self->m_nLightingVar == -1)
        return false;

    CFloatInput_InitFromKeyValues(&self->m_CloseRate, pMaterial, pKeyValues, "PupilCloseRate", true, 0.1f);
    CFloatInput_InitFromKeyValues(&self->m_OpenRate, pMaterial, pKeyValues, "PupilOpenRate", true, 0.03f);
    return true;
}

// @decomp va=0x140723560 symbol=CMatrixRotateProxy_Init status=cleaned name=CMatrixRotateProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CMatrixRotateProxy_Init(CMatrixRotateProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_nAxisVar = -1;
    const char* pAxisVarName = KeyValues_GetString(pKeyValues, "axisVar", "");
    if (pAxisVarName && pAxisVarName[0] != '\0')
    {
        self->m_nAxisVar = pMaterial->FindVarIndex(pAxisVarName, 3, 1);
    }
    if (!CFloatInput_InitFromKeyValues(&self->m_Angle, pMaterial, pKeyValues, "angle", true, 0.0f))
        return false;
    return CResultProxy_InitTyped(self, pMaterial, pKeyValues, 6);
}

// @decomp va=0x1407237a0 symbol=CTextureAtlasProxy_Init status=cleaned name=CTextureAtlasProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CTextureAtlasProxy_Init(CTextureAtlasProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    const char* pFrameSizeName = KeyValues_GetString(pKeyValues, "frameSize", "");
    if (!pFrameSizeName)
        return false;
    self->m_nFrameSizeVar = pMaterial->FindVarIndex(pFrameSizeName, 2, 0);
    if (self->m_nFrameSizeVar == -1)
        return false;

    const char* pFrameStartName = KeyValues_GetString(pKeyValues, "frameStart", "");
    if (!pFrameStartName)
        return false;
    self->m_nFrameStartVar = pMaterial->FindVarIndex(pFrameStartName, 2, 0);
    if (self->m_nFrameStartVar == -1)
        return false;

    self->m_nFrameCountVar = -1;
    const char* pFrameCountName = KeyValues_GetString(pKeyValues, "frameCount", "");
    if (pFrameCountName && pFrameCountName[0] != '\0')
    {
        self->m_nFrameCountVar = pMaterial->FindVarIndex(pFrameCountName, 2, 1);
    }
    return CResultProxy_InitTyped(self, pMaterial, pKeyValues, 6);
}

// @decomp va=0x1407552b0 symbol=CEnginePostMaterialProxy_Init status=cleaned name=CEnginePostMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CEnginePostMaterialProxy_Init(CEnginePostMaterialProxy* self, IMaterialStub* pMaterial, void* pKeyValues)
{
    self->m_pMaterial = pMaterial;
    self->m_nAAInternal1Var = pMaterial->FindVarIndex("$AAInternal1", 4, 1);
    self->m_nAAInternal3Var = pMaterial->FindVarIndex("$AAInternal3", 4, 1);
    self->m_nBloomEnableVar = pMaterial->FindVarIndex("$bloomEnable", 0, 1);
    self->m_nBloomAmountVar = pMaterial->FindVarIndex("$bloomAmount", 1, 1);
    self->m_nColCorrectEnableVar = pMaterial->FindVarIndex("$colCorrectEnable", 1, 1);
    self->m_nColCorrectNumLookupsVar = pMaterial->FindVarIndex("$colCorrect_NumLookups", 1, 1);
    self->m_nColCorrectDefaultWeightVar = pMaterial->FindVarIndex("$colCorrect_DefaultWeight", 1, 1);
    self->m_nColCorrectLookupWeightsVar = pMaterial->FindVarIndex("$colCorrect_LookupWeights", 1, 1);
    self->m_nLocalContrastVignetteStartVar = pMaterial->FindVarIndex("$localContrastVignetteStart", 1, 1);
    self->m_nLocalContrastVignetteEndVar = pMaterial->FindVarIndex("$localContrastVignetteEnd", 1, 1);
    self->m_nBlurredVignetteEnableVar = pMaterial->FindVarIndex("$blurredVignetteEnable", 0, 1);
    self->m_nBlurredVignetteScaleVar = pMaterial->FindVarIndex("$blurredVignetteScale", 1, 1);
    self->m_nFadeToBlackScaleVar = pMaterial->FindVarIndex("$fadeToBlackScale", 1, 1);
    self->m_nDofEnableVar = pMaterial->FindVarIndex("$dofenable", 0, 0);
    self->m_nZNearVar = pMaterial->FindVarIndex("$znear", 1, 0);
    self->m_nScreenBlurStrengthVar = pMaterial->FindVarIndex("$screenBlurStrength", 1, 1);
    self->m_nFadeColorVar = pMaterial->FindVarIndex("$fadeColor", 4, 1);
    self->m_nFadeVar = pMaterial->FindVarIndex("$fade", 0, 1);
    return true;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine material proxies, player recoil params, and render helpers
// ---------------------------------------------------------------------------

struct IMatVB1;
struct IMatVtblVB1
{
    u8   pad_00[0x370];
    void (*GetVec2)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x370
    void (*GetVec3)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x378
    void (*GetVec4)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x380
    u8   pad_388[0x28];
    void (*SetInt)(IMatVB1* pThis, u16 h, s32 val);                             // +0x3b0
    void (*SetFloat)(IMatVB1* pThis, u16 h, float val);                         // +0x3b8
    void (*SetVec2Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3c0
    void (*SetVec2)(IMatVB1* pThis, u16 h, float x, float y);                   // +0x3c8
    void (*SetVec3Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3d0
    void (*SetVec3)(IMatVB1* pThis, u16 h, float x, float y, float z);          // +0x3d8
    void (*SetVec4Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3e0
    void (*SetVec4)(IMatVB1* pThis, u16 h, float x, float y, float z, float w); // +0x3e8
};
struct IMatVB1
{
    IMatVtblVB1* vtbl;
};

struct CEnginePostMatProxyVB1
{
    u8       pad_00[0x08];
    IMatVB1* m_pMat;   // +0x08
    u8       pad_10[0x04];
    s16      m_h14;    // +0x14
    s16      m_h16;    // +0x16
    u8       pad_18[0x08];
    s16      m_h20;    // +0x20
    s16      m_h22;    // +0x22
    s16      m_h24;    // +0x24
    s16      m_h26;    // +0x26
    s16      m_h28;    // +0x28
    s16      m_h2A;    // +0x2a
    s16      m_h2C;    // +0x2c
    s16      m_h2E;    // +0x2e
    s16      m_h30;    // +0x30
    s16      m_h32;    // +0x32
};

struct IRenderCtxVB1
{
    u8    pad_00[0xf2158];
    float m_flF2158; // +0xf2158
};

struct VecProxy6E7VB1
{
    u8       pad_00[0x08];
    IMatVB1* m_pMat;   // +0x08
    u16      m_hVar;   // +0x10
    u16      pad_12;
    s32      m_nSize;  // +0x14
    s32      m_nComp;  // +0x18
};

struct RecoilData672VB1
{
    u8    pad_00[0x1810];
    float m_f1810; // +0x1810
    float m_f1814; // +0x1814
    float m_f1818; // +0x1818
    float m_f181C; // +0x181c
    float m_f1820; // +0x1820
    float m_f1824; // +0x1824
    s32   m_n1828; // +0x1828
    u8    pad_182c[0x29c];
};

struct Ent672VB1;
struct Ent672VtblVB1
{
    u8          pad_00[0x4b8];
    bool        (*Fn4B8)(Ent672VB1* pThis); // +0x4b8
    u8          pad_4c0[0x90];
    Ent672VB1*  (*Fn550)(Ent672VB1* pThis); // +0x550
    u8          pad_558[0x40];
    bool        (*Fn598)(Ent672VB1* pThis); // +0x598
    u8          pad_5a0[0x80];
    bool        (*Fn620)(Ent672VB1* pThis); // +0x620
};
struct Ent672VB1
{
    Ent672VtblVB1* vtbl;
    u8             pad_08[0x1a2c];
    s32            m_n1A34; // +0x1a34
    u8             pad_1a38[0x6bc];
    float          m_f20F4; // +0x20f4
    float          m_f20F8; // +0x20f8
    float          m_f20FC; // +0x20fc
    float          m_f2100; // +0x2100
    float          m_f2104; // +0x2104
    float          m_f2108; // +0x2108
    u8             pad_210c[0x134];
    u8*            m_p2240; // +0x2240
    u8             pad_2248[0x248];
    u8             m_b2490; // +0x2490
};

struct SubPanel747VB1;
struct SubPanel747VtblVB1
{
    u64  (*GetVPanel)(SubPanel747VB1* pThis);                  // +0x00
    u8   pad_08[0x780];
    void (*GetContentSize)(SubPanel747VB1* pThis, s32* w, s32* h); // +0x788
};
struct SubPanel747VB1
{
    SubPanel747VtblVB1* vtbl;
};

struct SubtitlePanelVB1;
struct SubtitlePanelVtblVB1
{
    u64  (*GetVPanel)(SubtitlePanelVB1* pThis);                // +0x00
    u8   pad_08[0x490];
    void (*DrawBox)(SubtitlePanelVB1* pThis, s32 x, s32 y, s32 w, s32 h, u32 color, float alpha, bool b1, bool b2); // +0x498
};
struct SubtitlePanelVB1
{
    SubtitlePanelVtblVB1* vtbl;
    u8                    pad_08[0x400];
    SubPanel747VB1*       m_pLabel; // +0x408
    s32                   m_n410;   // +0x410
    s32                   m_n414;   // +0x414
    s32                   m_n418;   // +0x418
};

struct IPanelSysVB1;
struct IPanelSysVtblVB1
{
    u8   pad_00[0x18];
    void (*GetPos)(IPanelSysVB1* pThis, u64 vp, s32* x, s32* y);  // +0x18
    u8   pad_20[0x40];
    void (*GetSize)(IPanelSysVB1* pThis, u64 vp, s32* w, s32* h); // +0x60
};
struct IPanelSysVB1
{
    IPanelSysVtblVB1* vtbl;
};

struct ConVarIntVB1
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct Ent75DVB1;
struct Ent75DVtblVB1
{
    u8    pad_00[0x50];
    u16   (*Fn50)(Ent75DVB1* pThis);                 // +0x50
    void* (*Fn58)(Ent75DVB1* pThis);                 // +0x58
    u8    pad_60[0x10];
    void  (*Fn70)(Ent75DVB1* pThis, void* pDst);     // +0x70
    u8    pad_78[0x48];
    float* (*FnC0)(Ent75DVB1* pThis);                // +0xc0
    u8    pad_c8[0x90];
    void  (*Fn158)(Ent75DVB1* pThis);                // +0x158
};
struct Ent75DVB1
{
    Ent75DVtblVB1* vtbl;
};

struct DrawItem75DVB1
{
    void* m_pMat;   // +0x00
    void* m_pMesh;  // +0x08
    u8    m_pad10[0x10];
    u16   m_w20;    // +0x20
    u16   m_pad22;
    u32   m_n24;    // +0x24
};

struct Mat48_75DVB1
{
    float m[12]; // 0x30 bytes
};

struct RenderCtx75DVB1;
struct RenderCtx75DVtblVB1
{
    u8   pad_00[0xd8];
    void (*Submit)(RenderCtx75DVB1* pThis, void* a2, void* a3, u32 nCount, DrawItem75DVB1* pItems, u32 nFlags); // +0xd8
};
struct RenderCtx75DVB1
{
    RenderCtx75DVtblVB1* vtbl;
};

struct AllocFnHolderVB1
{
    void* (*Alloc)(u32 nSize, u8 tag);
};

extern "C"
{
    extern s32              g_EP_14;
    extern float            g_EP_16;
    extern float            g_EP_20;
    extern float            g_EP_22;
    extern float            g_EP_24;
    extern float            g_EP_2C;
    extern s32              g_EP_28;
    extern IRenderCtxVB1*   g_pRCtx_755510;
    extern float            g_EP_2E;
    extern u8               g_EP_32Flag;
    extern float            g_EP_32Val;
    extern float            g_EP_30[4];

    extern RecoilData672VB1* g_pRecoilTable_672410;
    extern u8*               g_pDefaultWeap_672410;
    extern u32               g_Off_1810, g_Off_1814, g_Off_1818, g_Off_181C;
    extern u32               g_Off_1820, g_Off_1824, g_Off_1828;

    extern IPanelSysVB1*     g_pPanelSys_747130;
    extern ConVarIntVB1*     g_pSubMode_747130;

    extern void*           (*g_pAlloc_75DF10)(u32 nSize, u8 tag);
    extern RenderCtx75DVB1*  g_pRenderCtx_75DF10;
}

extern "C" {

// @decomp va=0x140755510 symbol=CEnginePostMaterialProxy_vfunc6_W8 status=cleaned name=CEnginePostMaterialProxy::vfunc_6 subsys=client_entities
void CEnginePostMaterialProxy_vfunc6_W8(CEnginePostMatProxyVB1* pThis)
{
    if (pThis->m_h14 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h14, g_EP_14);
    if (pThis->m_h16 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h16, g_EP_16);
    if (pThis->m_h20 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h20, g_EP_20);
    if (pThis->m_h22 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h22, g_EP_22);
    if (pThis->m_h24 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h24, g_EP_24 > 0.0f);
    if (pThis->m_h26 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h26, g_EP_24);
    if (pThis->m_h2C != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2C, g_EP_2C);
    if (pThis->m_h28 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h28, g_EP_28);
    if (pThis->m_h2A != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2A, g_pRCtx_755510->m_flF2158);
    if (pThis->m_h2E != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2E, g_EP_2E);
    if (pThis->m_h32 != -1)
    {
        s32 mode = (g_EP_32Flag != 0) ? 2 : 1;
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h32, (g_EP_32Val > 0.0f) ? mode : 0);
    }
    if (pThis->m_h30 != -1)
        pThis->m_pMat->vtbl->SetVec4Ptr(pThis->m_pMat, pThis->m_h30, g_EP_30);
}

// @decomp va=0x1406e7a50 symbol=MatProxy_SetVecComp_6E7A50 status=cleaned name=sub_1406e7a50 subsys=client_entities
void MatProxy_SetVecComp_6E7A50(VecProxy6E7VB1* pThis, float flVal)
{
    s32 sz = pThis->m_nSize;
    if (sz == 1)
    {
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_hVar, flVal);
        return;
    }
    if (sz == 0)
    {
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_hVar, static_cast<s32>(flVal));
        return;
    }

    s32 comp = pThis->m_nComp;
    if (comp >= 0)
    {
        if (comp >= sz)
            return;
        float vec[4];
        switch (sz)
        {
        case 2:
            pThis->m_pMat->vtbl->GetVec2(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec2Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        case 3:
            pThis->m_pMat->vtbl->GetVec3(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec3Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        case 4:
            pThis->m_pMat->vtbl->GetVec4(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec4Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        }
        return;
    }

    switch (sz)
    {
    case 2:
        pThis->m_pMat->vtbl->SetVec2(pThis->m_pMat, pThis->m_hVar, flVal, flVal);
        break;
    case 3:
        pThis->m_pMat->vtbl->SetVec3(pThis->m_pMat, pThis->m_hVar, flVal, flVal, flVal);
        break;
    case 4:
        pThis->m_pMat->vtbl->SetVec4(pThis->m_pMat, pThis->m_hVar, flVal, flVal, flVal, flVal);
        break;
    }
}

} // extern "C"

// Keep the running phase across groups to preserve the accumulated rounding.
extern "C" float Sin_141203360(float);

namespace
{
template<int Base>
static FORCEINLINE void EmitBeamSamples(float* samples, int index, float& phase, float step)
{
    samples[index + Base] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 1] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 2] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 3] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 4] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 5] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 6] = Sin_141203360(phase);
    phase += step;
    samples[index + Base + 7] = Sin_141203360(phase);
    phase += step;
}
}

// @decomp va=0x140769240 symbol=BuildBeamSineTable_140769240 status=cleaned name=BuildBeamSineTable subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildBeamSineTable_140769240(float* samples)
{
    const float step = 3.14159265358979323846f / 128;
    float phase = 0.0f;
    for (int i = 0; i < 128; i += 32)
    {
        EmitBeamSamples<0>(samples, i, phase, step);
        EmitBeamSamples<8>(samples, i, phase, step);
        EmitBeamSamples<16>(samples, i, phase, step);
        EmitBeamSamples<24>(samples, i, phase, step);
    }
}
