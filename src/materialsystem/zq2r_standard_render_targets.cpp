#include <new>
#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"
#include <emmintrin.h>
#include <cstring>

namespace StandardRenderTargets
{

struct IObj
{
    void** vtbl;
};

struct RenderTargetConfig
{
    u8 pad00[0x14];
    u8 flags_14;
    u8 pad15[0x17];
    u8 csmEnabled_2c;
    u8 pad2d[0x3];
    u32 staticShadowMode_30;
    u8 byte_34;
};

struct TexEntry
{
    u8 pad00[0x4e];
    u16 f0 : 2;
    u16 f2 : 2;
    u16 f4 : 7;
    u16 f11 : 5;
    u8 pad50[0x8];
};

struct CmdBuf
{
    u8 pad00[8];
    u8* base;
    u32 offset;
};

struct BindRTSlotCmd
{
    void* fn;
    s32 slot;
    u16 handle;
    u16 pad;
};

struct CMatRenderContextPtr
{
    IObj* p;
    FORCEINLINE CMatRenderContextPtr(IObj* pMatSys)
    {
        typedef IObj* (*GetCtxFn)(IObj*);
        p = reinterpret_cast<GetCtxFn>(pMatSys->vtbl[0x3f0 / 8])(pMatSys);
    }
    FORCEINLINE ~CMatRenderContextPtr()
    {
        typedef void (*VoidFn)(IObj*);
        reinterpret_cast<VoidFn>(p->vtbl[0x8 / 8])(p);
    }
    FORCEINLINE IObj* operator->() const { return p; }
};

struct TexDict
{
    u8 pad00[0xa0];
    alignas(16) IObj* entries[57];
};

extern "C"
{
extern IObj* g_pShaderAPI_14d40b378;
extern IObj* g_pMatSys_14d40b320;
extern IObj g_CmdLine_141f07600;
extern u8 g_bCmdLineInit_167208b0d;

extern s16 g_TexBase_141322f68;
extern TexEntry** g_TexTable_167200588;

extern TexDict g_TexDict_141986b60;
extern IObj* g_rt_WaterReflection_141986c00;
extern IObj* g_rt_Camera0_141986c08;
extern IObj* g_rt_Camera1_141986c10;
extern IObj* g_rt_Camera2_141986c18;
extern IObj* g_rt_CameraAlias0_141986c20;
extern IObj* g_rt_CameraAlias1_141986c28;
extern IObj* g_rt_CameraAlias2_141986c30;
extern IObj* g_rt_Camera3_141986c38;
extern IObj* g_rt_Camera4_141986c40;
extern IObj* g_rt_Camera5_141986c48;
extern IObj* g_rt_Camera6_141986c50;
extern IObj* g_rt_Camera7_141986c58;
extern IObj* g_rt_Camera8_141986c60;
extern IObj* g_rt_Camera9_141986c68;
extern IObj* g_rt_CSMShadowNull_141986c70;
extern IObj* g_rt_CSMShadowDepth_141986c78;
extern IObj* g_rt_StaticShadowDepth_141986c80;
extern IObj* g_rt_StaticShadowGeoCache_141986c88;
extern IObj* g_rt_SmallFB0_141986c90;
extern IObj* g_rt_SmallFB1_141986c98;
extern IObj* g_rt_TinyFB0_141986ca0;
extern IObj* g_rt_TinyFB1_141986ca8;
extern IObj* g_rt_StreakMid0_141986cb0;
extern IObj* g_rt_StreakMid1_141986cb8;
extern IObj* g_rt_StreakSmall0_141986cc0;
extern IObj* g_rt_StreakSmall1_141986cc8;
extern IObj* g_rt_Temp128_141986cd0;
extern IObj* g_rt_Temp16_141986cd8;
extern IObj* g_rt_Temp2_141986ce0;
extern IObj* g_rt_Exposure0_141986ce8;
extern IObj* g_rt_Exposure1_141986cf0;
extern IObj* g_rt_DoFSmall_141986cf8;
extern IObj* g_rt_SubsurfaceScatter_141986d00;
extern IObj* g_rt_ParticleLighting_141986d08;
extern IObj* g_rt_TSAA0_141986d10;
extern IObj* g_rt_TSAA1_141986d18;
extern IObj* g_rt_TSAA2_141986d20;
extern IObj* g_rt_MRT2TSAA0_141986d60;
extern IObj* g_rt_MRT2TSAA1_141986d68;
extern IObj* g_rt_MRT2TSAA2_141986d70;
extern IObj* g_rt_FullFrameFB_141986d78;
extern IObj* g_rt_FullFrameFB1_141986d80;
extern IObj* g_rt_FullFrameFBLDR_141986d88;
extern IObj* g_rt_VisQuery_141986d98;
extern u32 g_bStdRTsAllocated_14d40629c;

IObj* CreateRT_1403e6240(const char* name, s32 w, s32 h, s32 sizeMode, u32 fmt, u32 depth, u32 flags, u32 mip);
IObj* FindTex_1403e5990(const char* name);
IObj* CreateNullTex_1403d5740();
void InsertTex_1403e6a30(void* dict, const char* name, IObj** ppTex);
CmdBuf* Reserve_1403de660(void* playback, u32 bytes, u32 alignMask);
void Commit_1403df1b0(u32 bytes);
void PlaybackBindRT_1403e7060();
void BindRTSlot_140411680(s32 slot, u16 handle);
void RegisterVisQuery_140414df0(u16 handle);
void AllocateFrameBufferMRTs_1403e4b80(u8 hdr);
}

static FORCEINLINE u16 GetTexHandle(IObj* pTex)
{
    typedef u16 (*Fn)(IObj*, s32);
    return reinterpret_cast<Fn>(pTex->vtbl[0x158 / 8])(pTex, 0);
}

static FORCEINLINE void QueueBindRTSlot(s32 slot, u16 handle)
{
    CmdBuf* buf = Reserve_1403de660(reinterpret_cast<void*>(&PlaybackBindRT_1403e7060), sizeof(BindRTSlotCmd), 7);
    BindRTSlotCmd* cmd = reinterpret_cast<BindRTSlotCmd*>(buf->base + buf->offset);
    std::memset(&cmd->slot, 0, sizeof(u64));
    cmd->fn = reinterpret_cast<void*>(&BindRTSlot_140411680);
    cmd->slot = slot;
    cmd->handle = handle;
    Commit_1403df1b0(sizeof(BindRTSlotCmd));
}

static FORCEINLINE IObj* GetOrCreateNullTex(const char* name)
{
    IObj* pTex = FindTex_1403e5990(name);
    if (!pTex)
    {
        IObj* pCreated = CreateNullTex_1403d5740();
        if (!pCreated)
            return nullptr;
        typedef const char* (*GetNameFn)(IObj*);
        const char* texName = reinterpret_cast<GetNameFn>(pCreated->vtbl[0])(pCreated);
        InsertTex_1403e6a30(&g_TexDict_141986b60, texName, &pCreated);
        return pCreated;
    }
    return pTex;
}

static FORCEINLINE void ReleaseTexArray(TexDict* pDict)
{
    for (u64 i = 0; i < 57; ++i)
    {
        IObj* pTex = pDict->entries[i];
        if (pTex)
        {
            typedef void (*ReleaseTexFn)(IObj*, s32);
            reinterpret_cast<ReleaseTexFn>(pTex->vtbl[0x70 / 8])(pTex, -1);
        }
    }
}

} // namespace StandardRenderTargets

using namespace StandardRenderTargets;

// @decomp va=0x1403e37f0 symbol=TexMgr_AllocateStandardRenderTargets status=cleaned name=TexMgr_AllocateStandardRenderTargets subsys=rendering
extern "C" void TexMgr_AllocateStandardRenderTargets(const RenderTargetConfig* pCfg)
{
    typedef u32 (*GetFmtFn)(IObj*);
    typedef s32 (*ParmValueFn)(IObj*, const char*, s32);
    typedef void (*GetSizeFn)(IObj*, s32*, s32*);
    typedef void (*GetShadowSizeFn)(IObj*, s32*, s32*, const RenderTargetConfig*);
    typedef void* (*FindRawTexFn)(IObj*, const char*, s32);
    typedef void (*SetShadowTexFn)(IObj*, void*, void*, void*, void*);
    typedef IObj* (*GetCtxFn)(IObj*);
    typedef void (*CtxTexFn)(IObj*, void*);
    typedef void (*VoidFn)(IObj*);

    u32 ldrFmt = reinterpret_cast<GetFmtFn>(g_pShaderAPI_14d40b378->vtbl[0x1d0 / 8])(g_pShaderAPI_14d40b378);
    u32 hdrFmt = reinterpret_cast<GetFmtFn>(g_pShaderAPI_14d40b378->vtbl[0x1c0 / 8])(g_pShaderAPI_14d40b378);

    IObj* pCmdLine = (g_bCmdLineInit_167208b0d == 0) ? nullptr : &g_CmdLine_141f07600;
    s32 reflSize = reinterpret_cast<ParmValueFn>(pCmdLine->vtbl[0x40 / 8])(pCmdLine, "-reflectionTextureSize", 512);
    g_rt_WaterReflection_141986c00 = CreateRT_1403e6240("_rt_WaterReflection", reflSize, reflSize, 0, hdrFmt, 4, 0x8000c, 1);

    s32 thirdW;
    s32 camW;
    {
        s32 bbW, bbH;
        reinterpret_cast<GetSizeFn>(g_pShaderAPI_14d40b378->vtbl[0x1c8 / 8])(g_pShaderAPI_14d40b378, &bbW, &bbH);

        s32 camH = (bbH * 408) / 1080;
        s32 halfH = bbH / 2;
        s32 limitH = (camH >= halfH) ? halfH : camH;
        s32 w3 = bbW / 3;
        thirdW = (limitH < w3) ? limitH : w3;
        camW = thirdW * 2;
    }

    g_rt_Camera0_141986c08 = CreateRT_1403e6240("_rt_Camera0", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera1_141986c10 = CreateRT_1403e6240("_rt_Camera1", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera2_141986c18 = CreateRT_1403e6240("_rt_Camera2", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_CameraAlias0_141986c20 = g_rt_Camera0_141986c08;
    g_rt_CameraAlias1_141986c28 = g_rt_Camera1_141986c10;
    g_rt_CameraAlias2_141986c30 = g_rt_Camera2_141986c18;

    g_rt_Camera3_141986c38 = CreateRT_1403e6240("_rt_Camera3", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera4_141986c40 = CreateRT_1403e6240("_rt_Camera4", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera5_141986c48 = CreateRT_1403e6240("_rt_Camera5", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera6_141986c50 = CreateRT_1403e6240("_rt_Camera6", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera7_141986c58 = CreateRT_1403e6240("_rt_Camera7", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera8_141986c60 = CreateRT_1403e6240("_rt_Camera8", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);
    g_rt_Camera9_141986c68 = CreateRT_1403e6240("_rt_Camera9", thirdW, camW, 0, hdrFmt, 2, 0x80000, 1);

    g_rt_SmallFB0_141986c90 = CreateRT_1403e6240("_rt_SmallFB0", 0, 0, 7, hdrFmt, 2, 0x8110000c, 0);
    g_rt_SmallFB1_141986c98 = CreateRT_1403e6240("_rt_SmallFB1", 0, 0, 7, hdrFmt, 2, 0x8110000c, 0);
    g_rt_TinyFB0_141986ca0 = CreateRT_1403e6240("_rt_TinyFB0", 0, 0, 8, hdrFmt, 2, 0xc, 0);
    g_rt_TinyFB1_141986ca8 = CreateRT_1403e6240("_rt_TinyFB1", 0, 0, 8, hdrFmt, 2, 0xc, 0);
    g_rt_StreakMid0_141986cb0 = CreateRT_1403e6240("_rt_StreakMid_0", 0, 0, 9, hdrFmt, 2, 0xc, 0);
    g_rt_StreakMid1_141986cb8 = CreateRT_1403e6240("_rt_StreakMid_1", 0, 0, 9, hdrFmt, 2, 0xc, 0);
    g_rt_StreakSmall0_141986cc0 = CreateRT_1403e6240("_rt_StreakSmall_0", 0, 0, 10, hdrFmt, 2, 0xc, 0);
    g_rt_StreakSmall1_141986cc8 = CreateRT_1403e6240("_rt_StreakSmall_1", 0, 0, 10, hdrFmt, 2, 0xc, 0);
    g_rt_Temp128_141986cd0 = CreateRT_1403e6240("_rt_Temp128", 0, 0, 11, 0x26, 2, 0x10000c, 0);
    g_rt_Temp16_141986cd8 = CreateRT_1403e6240("_rt_Temp16", 0, 0, 12, 0x26, 2, 0x10000c, 0);
    g_rt_Temp2_141986ce0 = CreateRT_1403e6240("_rt_Temp2", 0, 0, 13, 0x26, 2, 0x10000c, 0);
    g_rt_Exposure0_141986ce8 = CreateRT_1403e6240("_rt_Exposure0", 0, 0, 14, 0x26, 2, 0x10000c, 0);
    g_rt_Exposure1_141986cf0 = CreateRT_1403e6240("_rt_Exposure1", 0, 0, 14, 0x26, 2, 0x10000c, 0);
    new (&g_rt_DoFSmall_141986cf8) IObj*(CreateRT_1403e6240("_rt_DoF_Small", 0, 0, 7, hdrFmt, 2, 0x8110000c, 0));

    s32 sssSizeMode = (pCfg->flags_14 & 8) ? 3 : 6;
    IObj* pSSS = CreateRT_1403e6240("_rt_Subsurface_Scatter", 0, 0, sssSizeMode, hdrFmt, 2, 0x110000c, 0);
    new (&g_rt_SubsurfaceScatter_141986d00) IObj*(pSSS);
    QueueBindRTSlot(0x27, GetTexHandle(pSSS));
    {
        u16 hh = GetTexHandle(g_rt_SubsurfaceScatter_141986d00);
        u32 idx = static_cast<s16>(hh) - g_TexBase_141322f68;
        g_TexTable_167200588[static_cast<u32>(idx) >> 7][idx & 0x7f].f0 = 1;
    }
    {
        s32 h = static_cast<s16>(GetTexHandle(g_rt_SubsurfaceScatter_141986d00));
        u32 idx = h - g_TexBase_141322f68;
        g_TexTable_167200588[static_cast<u32>(idx) >> 7][idx & 0x7f].f4 = 0;
    }

    IObj* pParticleLighting = CreateRT_1403e6240("_rt_Particle_Lighting", 0x800, 0x400, 0, 0x18, 2, 0x10010c, 0);
    new (&g_rt_ParticleLighting_141986d08) IObj*(pParticleLighting);
    QueueBindRTSlot(0x28, GetTexHandle(pParticleLighting));

    QueueBindRTSlot(0x23, GetTexHandle(g_rt_Exposure0_141986ce8));

    IObj* pVisQuery = CreateRT_1403e6240("_rt_VisQuery", 0x20, 0x20, 0, 0x1b, 2, 0, 0);
    new (&g_rt_VisQuery_141986d98) IObj*(pVisQuery);
    RegisterVisQuery_140414df0(GetTexHandle(pVisQuery));

    new (&g_rt_CSMShadowNull_141986c70) IObj*(GetOrCreateNullTex("_rt_CSMShadowNull"));

    void* tNull;
    void* tCSM;
    void* tStatic;
    void* tGeo;
    {
        u8 csmEnabled = pCfg->csmEnabled_2c;
        s32 w, h;
        s32 csmW, csmH;
        if (csmEnabled)
        {
            csmW = 0;
            csmH = 0;
            reinterpret_cast<GetShadowSizeFn>(g_pShaderAPI_14d40b378->vtbl[0x1f0 / 8])(g_pShaderAPI_14d40b378, &csmW, &csmH, pCfg);
            h = csmH;
            w = csmW;
        }
        else
        {
            w = 1;
            h = 1;
        }
        g_rt_CSMShadowDepth_141986c78 = CreateRT_1403e6240("_rt_CSMShadowDepth", w, h, 0, 0x30, 5, 0x4010000c, 0);

        u32 staticFmt = pCfg->byte_34 ? 0x2fu : 0x30u;
        g_rt_StaticShadowGeoCache_141986c88 = nullptr;
        if (csmEnabled && pCfg->staticShadowMode_30 != 0)
        {
            s32 sW = 0;
            s32 sH = 0;
            reinterpret_cast<GetShadowSizeFn>(g_pShaderAPI_14d40b378->vtbl[0x1f8 / 8])(g_pShaderAPI_14d40b378, &sW, &sH, pCfg);
            g_rt_StaticShadowDepth_141986c80 = CreateRT_1403e6240("_rt_StaticShadowDepth", sW, sH, 0, staticFmt, 5, 0x4000000c, 0);
            switch (pCfg->staticShadowMode_30)
            {
            case 2:
            case 3:
                g_rt_StaticShadowGeoCache_141986c88 = CreateRT_1403e6240("_rt_StaticShadowGeoCache", sW, sH, 0, staticFmt, 5, 0x4000000c, 0);
                break;
            default:
                break;
            }
        }
        else
        {
            g_rt_StaticShadowDepth_141986c80 = CreateRT_1403e6240("_rt_StaticShadowDepth", 1, 1, 0, 0x30, 5, 0x4000000c, 0);
        }

        if (!g_rt_StaticShadowGeoCache_141986c88)
        {
            g_rt_StaticShadowGeoCache_141986c88 = CreateRT_1403e6240("_rt_StaticShadowGeoCache", 1, 1, 0, staticFmt, 5, 0x4000000c, 0);
        }

        tNull = reinterpret_cast<FindRawTexFn>(g_pShaderAPI_14d40b378->vtbl[0x378 / 8])(g_pShaderAPI_14d40b378, "_rt_CSMShadowNull", 0);
        tCSM = reinterpret_cast<FindRawTexFn>(g_pShaderAPI_14d40b378->vtbl[0x378 / 8])(g_pShaderAPI_14d40b378, "_rt_CSMShadowDepth", 0);
        tStatic = reinterpret_cast<FindRawTexFn>(g_pShaderAPI_14d40b378->vtbl[0x378 / 8])(g_pShaderAPI_14d40b378, "_rt_StaticShadowDepth", 0);
        tGeo = reinterpret_cast<FindRawTexFn>(g_pShaderAPI_14d40b378->vtbl[0x378 / 8])(g_pShaderAPI_14d40b378, "_rt_StaticShadowGeoCache", 0);
        reinterpret_cast<SetShadowTexFn>(g_pShaderAPI_14d40b378->vtbl[0x200 / 8])(g_pShaderAPI_14d40b378, tNull, tCSM, tStatic, tGeo);
    }

    CMatRenderContextPtr pCtx(g_pMatSys_14d40b320);
    reinterpret_cast<CtxTexFn>(pCtx->vtbl[0x3e0 / 8])(pCtx.p, tCSM);
    reinterpret_cast<CtxTexFn>(pCtx->vtbl[0x3f0 / 8])(pCtx.p, tStatic);

    s32 fbSizeMode = (pCfg->flags_14 & 8) ? 15 : 3;
    IObj* pFullFrameFB = CreateRT_1403e6240("_rt_FullFrameFB", 1, 1, fbSizeMode, hdrFmt, 2, 0x118000c, 9);
    new (&g_rt_FullFrameFB_141986d78) IObj*(pFullFrameFB);
    {
        u16 handle = GetTexHandle(pFullFrameFB);
        s32 idx = s16(handle) - _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_TexBase_141322f68));
        u64 offset;
        _addcarry_u64(0, u32(idx), 0, &offset);
        u32 page;
        _addcarry_u32(0, u32(idx), 0, &page);
        g_TexTable_167200588[page >> 7][offset & 0x7f].f0 = 1;
    }
    g_rt_FullFrameFB1_141986d80 = CreateRT_1403e6240("_rt_FullFrameFB1", 1, 1, fbSizeMode, hdrFmt, 2, 0x18000c, 9);
    g_rt_FullFrameFBLDR_141986d88 = CreateRT_1403e6240("_rt_FullFrameFB_LDR", 1, 1, 3, ldrFmt, 2, 0x18000c, 9);

    g_rt_TSAA0_141986d10 = CreateRT_1403e6240("_rt_TSAA_0", 0, 0, 3, hdrFmt, 1, 0x18000c, 9);
    g_rt_TSAA1_141986d18 = CreateRT_1403e6240("_rt_TSAA_1", 0, 0, 3, hdrFmt, 1, 0x18000c, 9);
    g_rt_TSAA2_141986d20 = CreateRT_1403e6240("_rt_TSAA_2", 0, 0, 3, hdrFmt, 1, 0x18000c, 9);
    g_rt_MRT2TSAA0_141986d60 = CreateRT_1403e6240("_rt_MRT2_TSAA_0", 0, 0, 3, 0x45, 2, 0x18000c, 9);
    g_rt_MRT2TSAA1_141986d68 = CreateRT_1403e6240("_rt_MRT2_TSAA_1", 0, 0, 3, 0x45, 2, 0x18000c, 9);
    g_rt_MRT2TSAA2_141986d70 = CreateRT_1403e6240("_rt_MRT2_TSAA_2", 0, 0, 3, 0x45, 2, 0x18000c, 9);

    QueueBindRTSlot(8, GetTexHandle(g_rt_FullFrameFB_141986d78));
    QueueBindRTSlot(9, GetTexHandle(g_rt_FullFrameFB1_141986d80));
    QueueBindRTSlot(10, GetTexHandle(g_rt_TSAA0_141986d10));
    QueueBindRTSlot(11, GetTexHandle(g_rt_TSAA1_141986d18));
    QueueBindRTSlot(12, GetTexHandle(g_rt_TSAA2_141986d20));
    QueueBindRTSlot(13, GetTexHandle(g_rt_MRT2TSAA0_141986d60));
    QueueBindRTSlot(14, GetTexHandle(g_rt_MRT2TSAA1_141986d68));
    QueueBindRTSlot(15, GetTexHandle(g_rt_MRT2TSAA2_141986d70));

    g_TexDict_141986b60.entries[53] = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(&g_TexDict_141986b60.entries[54]), _mm_setzero_si128());

    ReleaseTexArray(&g_TexDict_141986b60);

    AllocateFrameBufferMRTs_1403e4b80((pCfg->flags_14 >> 3) & 1);
    g_bStdRTsAllocated_14d40629c = 1;
    reinterpret_cast<VoidFn>(g_pMatSys_14d40b320->vtbl[0x170 / 8])(g_pMatSys_14d40b320);
}
