// Source Engine Mathlib: Vector, Matrix3x4, Bounds, Color & Engine Math Helpers
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <xmmintrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct CycleRange_t
{
    u8    m_pad00[0x40];
    float m_flWrapThreshold; // +0x40
    float m_flStart;         // +0x44
    float m_flMid;           // +0x48
    float m_flEnd;           // +0x4C
};

struct Matrix3x4_t
{
    float m[3][4];
};

struct NetChanTimeout_t
{
    u8    m_pad00[0x16C];
    float m_flTimeout; // +0x16C
};

struct ClientChanEntry_t
{
    u32   m_nVal00;
    float m_flVal04;
    u32   m_nVal08;
    u32   m_nVal0C;
};

struct ClientChanSlot_t
{
    u8                m_pad00[0x220];
    ClientChanEntry_t m_Entries[128]; // +0x220..+0xA1F
    u8                m_padA20[0x228]; // total size 0xC48
};

struct StudioRelocBlock_t
{
    u64 m_header[2];
    u64 m_ptr[9][2];
    u64 m_tail[8];
};

struct HostStateTransition_t
{
    u8    m_bActive;        // +0x00
    u8    m_bFlag01;        // +0x01
    u8    m_pad02[0x0A];
    u8    m_bFlag0C;        // +0x0C
    u8    m_pad0D[3];
    float m_flStartTime;    // +0x10
    u32   m_pad14;
    u8    m_bFlag18;        // +0x18
    u8    m_pad19[0xEC97];
    u8    m_bFlagECB0;      // +0xECB0
    u8    m_padECB1[0xB87];
    u8    m_bFlagF838;      // +0xF838
};

struct ModelLoaderBoundsSlot_t
{
    u8     m_pad00[0x118];
    Vector m_vecMins; // +0x118
    Vector m_vecMaxs; // +0x124
    u8     m_pad130[0x30]; // stride 0x160
};

struct CModelLoaderBounds_t
{
    u8                       m_pad00[0x68];
    ModelLoaderBoundsSlot_t* m_pSlots; // +0x68
};

struct StudioVModelEntryM_t
{
    u64   m_pad00;
    void* m_pAnimDesc;
    u64   m_pad10;
};

struct StudioVModelM_t
{
    u64                   m_pad00;
    StudioVModelEntryM_t* m_pAnims;
};

struct StudioHdrRawM_t
{
    u8  m_pad00[0xC0];
    u32 m_nNumLocalAnim;
    s32 m_nLocalAnimIdx;
};

struct CStudioHdrM_t
{
    void*            m_pad00;
    StudioHdrRawM_t* m_pStudioHdr;
    StudioVModelM_t* m_pVModel;
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern s32    g_nMemUsed;
extern s32    g_nMemBase;
extern s32    g_GammaTable[1024];
extern s32    g_VoiceAudioTable[256];
extern float  g_flMaxAudioDist;
extern float  g_flMinAudioDist;
extern Vector g_vecRenderLightOrigin;
extern u8     g_RenderLightData0[16];
extern u8     g_RenderLightData1[16];
extern u8     g_RenderLightData2[16];
extern float  g_flRenderViewFov;
extern u32    g_nRenderViewFlags;
extern float  g_flRenderViewOriginX;
extern float  g_flRenderViewOriginY;
extern float  g_flRenderViewOriginZ;
extern ClientChanSlot_t* g_pClientChanSlots;
extern float  g_flHostTimescaleBase;
struct FloatConVar_t { u8 m_pad00[0x68]; float m_flVal; };
extern FloatConVar_t* g_pHostTimescaleConVar;

extern void   RenderView_SetupLight(void* pOut, void* pData1, void* pData0, void* pData2);
extern float  SendTable_DecodeFloatVal(void* a, void* b, void* c);
extern double Plat_FloatTime_Math();
extern float  StudioHdr_GetAnimCycleRate(const CStudioHdrM_t* self, void* pAnimDesc, s32 nSeq, const float* pPose);
}

// ============================================================================
// Vector, Matrix & Engine Math Functions
// ============================================================================

// @decomp va=0x1401ccaa0 symbol=CycleRange_IsInRange status=cleaned name=CycleRange_IsInRange subsys=engine_core
extern "C" DECOMP_NOINLINE bool CycleRange_IsInRange(const CycleRange_t* self, float flCycle)
{
    float flEnd = self->m_flEnd;
    if (flEnd > 1.0f && flCycle < self->m_flWrapThreshold)
    {
        flCycle += 1.0f;
    }
    if (flCycle < self->m_flStart)
        return false;
    return flCycle < flEnd;
}

// @decomp va=0x1401d1dd0 symbol=VectorLerp status=cleaned name=VectorLerp subsys=engine_core
extern "C" DECOMP_NOINLINE void VectorLerp(const Vector* src1, const Vector* src2, float t, Vector* pDest)
{
    pDest->x = src1->x + (src2->x - src1->x) * t;
    pDest->y = src1->y + (src2->y - src1->y) * t;
    pDest->z = src1->z + (src2->z - src1->z) * t;
}

// @decomp va=0x1401e3630 symbol=StudioRelocBlock_CopyAndFixup status=cleaned name=StudioRelocBlock_CopyAndFixup subsys=engine_core
extern "C" DECOMP_NOINLINE void StudioRelocBlock_CopyAndFixup(StudioRelocBlock_t* pDst, const StudioRelocBlock_t* pSrc)
{
    *pDst = *pSrc;
    uintptr_t base = (uintptr_t)pSrc;
    pDst->m_ptr[0][0] = base + pSrc->m_ptr[0][0];
    pDst->m_ptr[1][0] = base + pSrc->m_ptr[1][0];
    pDst->m_ptr[2][0] = base + pSrc->m_ptr[2][0];
    pDst->m_ptr[3][0] = base + pSrc->m_ptr[3][0];
    pDst->m_ptr[4][0] = base + pSrc->m_ptr[4][0];
    pDst->m_ptr[5][0] = base + pSrc->m_ptr[5][0];
    pDst->m_ptr[6][0] = base + pSrc->m_ptr[6][0];
    pDst->m_ptr[7][0] = base + pSrc->m_ptr[7][0];
    pDst->m_ptr[8][0] = base + pSrc->m_ptr[8][0];
}

// @decomp va=0x1401fe230 symbol=CEngineClient_GetMemUsagePct status=cleaned name=CEngineClient::vfunc_65 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetMemUsagePct()
{
    return ((float)(g_nMemUsed - g_nMemBase) / 12582912.0f) * 100.0f;
}

// @decomp va=0x1402045a0 symbol=CEngineClient_LinearToGammaVec status=cleaned name=CEngineClient::vfunc_206 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_LinearToGammaVec(void* /*self*/, const Vector* pIn, Vector* pOut)
{
    s32 ix = (s32)(pIn->x * 1023.0f);
    if (ix < 0) ix = 0;
    if (ix > 1023) ix = 1023;
    pOut->x = (float)g_GammaTable[ix] / 255.0f;

    s32 iy = (s32)(pIn->y * 1023.0f);
    if (iy < 0) iy = 0;
    if (iy > 1023) iy = 1023;
    pOut->y = (float)g_GammaTable[iy] / 255.0f;

    s32 iz = (s32)(pIn->z * 1023.0f);
    if (iz < 0) iz = 0;
    if (iz > 1023) iz = 1023;
    pOut->z = (float)g_GammaTable[iz] / 255.0f;
}

// @decomp va=0x140204660 symbol=CEngineClient_GetVoiceGainTable status=cleaned name=CEngineClient::vfunc_207 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetVoiceGainTable(void* /*self*/, s32 nIdx)
{
    return (float)g_VoiceAudioTable[nIdx] * 0.0037878789007663727f;
}

// @decomp va=0x140229370 symbol=Matrix3x4_IsIdentity status=cleaned name=Matrix3x4_IsIdentity subsys=engine_core
extern "C" DECOMP_NOINLINE bool Matrix3x4_IsIdentity(const Matrix3x4_t* pMat)
{
    return pMat->m[0][0] == 1.0f && pMat->m[0][1] == 0.0f && pMat->m[0][2] == 0.0f && pMat->m[0][3] == 0.0f
        && pMat->m[1][0] == 0.0f && pMat->m[1][1] == 1.0f && pMat->m[1][2] == 0.0f && pMat->m[1][3] == 0.0f
        && pMat->m[2][0] == 0.0f && pMat->m[2][1] == 0.0f && pMat->m[2][2] == 1.0f && pMat->m[2][3] == 0.0f;
}

// @decomp va=0x14025fc90 symbol=CNetChan_ClampTimeout status=cleaned name=CNetChan_ClampTimeout subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetChan_ClampTimeout(NetChanTimeout_t* self)
{
    float t = self->m_flTimeout;
    if (t > 3600.0f)
    {
        self->m_flTimeout = 3600.0f;
    }
    else if (t <= 0.0f)
    {
        self->m_flTimeout = -1.0f;
    }
    else if (t < 3.0f)
    {
        self->m_flTimeout = 3.0f;
    }
}

// @decomp va=0x1402869f0 symbol=CVRenderView_SetLightOrigin status=cleaned name=CVRenderView::vfunc_24 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_SetLightOrigin(
    void* /*self*/,
    const Vector* pOrigin,
    void* pOut)
{
    g_vecRenderLightOrigin.x = pOrigin->x;
    g_vecRenderLightOrigin.y = pOrigin->y;
    g_vecRenderLightOrigin.z = pOrigin->z;
    RenderView_SetupLight(pOut, g_RenderLightData1, g_RenderLightData0, g_RenderLightData2);
}

// @decomp va=0x1402b3fe0 symbol=ColorRamp_Falloff status=cleaned name=ColorRamp_Falloff subsys=engine_core
extern "C" DECOMP_NOINLINE float ColorRamp_Falloff(void* /*self*/, float t)
{
    if (t < 0.25f)
        return 1.0f;
    return 1.0f - (t - 0.25f) / 0.75f;
}

// @decomp va=0x1401c8a30 symbol=Vector_ScaleRet status=cleaned name=Vector_ScaleRet subsys=engine_core
extern "C" DECOMP_NOINLINE Vector* Vector_ScaleRet(const Vector* a, Vector* __restrict pOut, float flScale)
{
    float x = flScale * a->x;
    float y = flScale * a->y;
    float z = flScale * a->z;
    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
    return pOut;
}

// @decomp va=0x1401cb140 symbol=Vector_SubRet status=cleaned name=Vector_SubRet subsys=engine_core
extern "C" DECOMP_NOINLINE Vector* Vector_SubRet(const Vector* a, Vector* __restrict pOut, const Vector* b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
    return pOut;
}

// @decomp va=0x140204d40 symbol=CEngineClient_GetChanEntryFloat status=cleaned name=CEngineClient::vfunc_235 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetChanEntryFloat(void* /*self*/, s32 nSlot, s32 nIdx)
{
    ClientChanSlot_t* pSlots = g_pClientChanSlots;
    if (pSlots)
    {
        return pSlots[nSlot].m_Entries[nIdx & 0x7F].m_flVal04;
    }
    return 0.0f;
}

// @decomp va=0x140204e90 symbol=CEngineClient_GetScaledTimescale status=cleaned name=CEngineClient::vfunc_250 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetScaledTimescale()
{
    return g_flHostTimescaleBase * g_pHostTimescaleConVar->m_flVal;
}

// @decomp va=0x140216d00 symbol=SendTable_DecodeFloatToPtr status=cleaned name=SendTable_DecodeFloatToPtr subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeFloatToPtr(void* a, void* b, void* c, float* pOut)
{
    *pOut = SendTable_DecodeFloatVal(a, b, c);
}
