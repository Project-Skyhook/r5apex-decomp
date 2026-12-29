// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <cstring>
#include <string.h>

// --- Merged from sc6_utlvec160_add.cpp ---
namespace src_m0 {
// CUtlVector<Elem160>::AddToTail keeping a cached base pointer at +0x20.

namespace
{
struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
};

extern "C" IMemAlloc* g_Global_14D40B538;
extern "C" IMemAlloc* sub_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_Global_14D40B538)
        g_Global_14D40B538 = sub_140462930();
    return g_Global_14D40B538;
}

template <typename T, s64 InitCount>
struct CUtlMemory
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = static_cast<T*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

struct alignas(16) Elem160 { u8 d[0xA0]; };

struct CUtlVectorCached
{
    CUtlMemory<Elem160, 1> m_Memory;
    s32 m_Size;
    u32 pad1C;
    Elem160* m_pElements;
};
}

// @decomp va=0x1403d4c30 symbol=UtlVec160_AddToTail_1403D4C30 status=cleaned name=sub_1403d4c30 subsys=rendering
extern "C" DECOMP_NOINLINE s32 UtlVec160_AddToTail_1403D4C30(CUtlVectorCached* self, const Elem160* src)
{
    if (self->m_Size >= self->m_Memory.m_nAllocationCount)
        self->m_Memory.EnsureCapacity(self->m_Memory.m_nAllocationCount + 1);
    self->m_pElements = self->m_Memory.m_pMemory;
    s32 elem = self->m_Size++;
    self->m_Memory.m_pMemory[elem] = *src;
    return self->m_Size - 1;
}
} // namespace src_m0

// --- Merged from zq2r_standard_render_targets.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zqrd_context.cpp ---
namespace src_m2 {
// Rendering: copies render context state and backing arrays.


namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void OutOfMem_140464c60(const char*, ...);

template<class T>
struct Stack
{
    T* data;
    s64 capacity;
    s64 growth;
    int count;
    T* elements;

    FORCEINLINE void Reserve(s64 requested)
    {
        if (capacity < requested)
        {
            if (growth < 0)
                OutOfMem_140464c60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", requested, capacity);
            capacity = requested;
            if (data)
                data = static_cast<T*>(VectorAllocatorInstance()->Realloc(data, capacity * sizeof(T)));
            else
            {
                size_t bytes = capacity * sizeof(T);
                data = static_cast<T*>(VectorAllocatorInstance()->Alloc(bytes));
            }
        }
        elements = data;
    }
};
struct State { byte data[160]; };
struct Plane { float values[4]; };
struct Context
{
    byte prefix[0x18];
    void* target;
    int mode;
    void* material;
    byte parameters[32];
    byte reserved[8];
    Stack<State> states;
    Stack<Plane> planes;
    byte padding[0x50];
    byte active : 1;
    byte reservedFlag : 1;
    byte clipping : 1;
};
extern "C" int PushState_1403D4C30(Stack<State>*, const State*);
extern "C" int PushPlane_1403D4DC0(Stack<Plane>*, const Plane*);
}

// @decomp va=0x1403d2590 symbol=CopyContext_1403D2590 status=cleaned name=CopyContext subsys=rendering
extern "C" DECOMP_NOINLINE void CopyContext_1403D2590(Context* dst, const Context* src)
{
    dst->target = src->target;
    dst->mode = src->mode;
    dst->material = src->material;
    memcpy(dst->parameters, src->parameters, sizeof(dst->parameters));
    dst->active = src->active;
    *reinterpret_cast<volatile int*>(&dst->states.count) = 0;
    dst->states.Reserve(src->states.count);
    for (int i = 0; i < src->states.count; ++i)
        PushState_1403D4C30(&dst->states, &src->states.data[i]);
    dst->planes.count = 0;
    dst->planes.Reserve(src->planes.count);
    for (int i = 0; i < src->planes.count; ++i)
        PushPlane_1403D4DC0(&dst->planes, &src->planes.data[i]);
    dst->clipping = src->clipping;
}
} // namespace src_m2

// --- Merged from zqrd_targetmips.cpp ---
namespace src_m3 {
namespace
{
struct Texture
{
    void** methods;
    u16 name;
    u16 reserved;
    int id;
    int state;
    byte pad[38];
    u16 width;
    u16 height;
    byte rest[34];
    int depthMode;
    int sizeMode;
    int options;
};
struct ImageFormat
{
    const char* name;
    u8 beforeLayout[4];
    u8 layout;
    u8 afterLayout[3];
};
struct Symbols
{
    byte storage[0x60];
    volatile long lock;
    u32 owner;
};
struct Config
{
    struct Methods
    {
        void* pad[23];
        int (*HDRType)(Config*);
    }* methods;
};
extern "C" const char* NormalizeTextureName_1403D5380(const char*, char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const ImageFormat g_Formats_141716900[128];
extern "C" void TexAlloc_1403D5A10(Texture*, int, int, int, int, int, int, int);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
static DECOMP_NOINLINE int TargetNameCompare_140466D30(const char* left, const char* right)
{
    int x = byte(*left);
    int y = byte(*right);
    if (x == y)
    {
        if (!x)
            return 0;
    }
    else
    {
        if (!y)
            return x - y;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y)
            return x - y;
    }
    return TargetNameCompare_140466D30(left + 1, right + 1);
}

extern "C" void GlobalTable47f_InitOnce_w6e();
extern "C" void WaitLock_1404630A0(volatile long*);
extern "C" void AddSymbol_140480280(Symbols*, u16*, const char*);
extern "C" void ComputeSize_1403D5E30(Texture*, int*, int*);
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" int g_TargetId_1696A9FB0;
extern "C" int g_TargetId_1696A9FAC;
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" Config g_Config_141F03730;
extern "C" int g_Width_14D3F7F50, g_Height_14D3F7F54;

static FORCEINLINE void Normalize(char* dst, const char* src)
{
    ptrdiff_t length = strlen(src) + 1;
    ptrdiff_t end;
    if (length <= 5 || TargetNameCompare_140466D30(src + length - 5, ".hdr"))
    {
        _ReadWriteBarrier();
        end = strlen(src) - 1;
        for (; end > 0; --end)
        {
            if (src[end] == '.' || src[end] == '/' || src[end] == '\\')
                break;
        }
        if (end > 0 && src[end] != '\\' && src[end] != '/' && end < 260)
        {
            ptrdiff_t count = end < 259 ? end : 259;
            memcpy(dst, src, count);
            dst[count] = 0;
            goto lower;
        }
    }
    strncpy(dst, src, 260);
    dst[259] = 0;
lower:
    _strlwr(dst);
    for (char* p = dst; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '/';
}

static FORCEINLINE void SetName(Texture* self, const char* name, int& counter)
{
    char normalized[260];
    if (name)
        InitSymbol_14047FE40(&self->name, NormalizeTextureName_1403D5380(name, normalized));
    else
    {
        char generated[128];
        Format_14047CBE0(generated, sizeof(generated), "__render_target_%d", counter);
        ++counter;
        char symbolName[260];
        Normalize(symbolName, generated);
        GlobalTable47f_InitOnce_w6e();
        Symbols* table = g_Symbols_14D40E7D0;
        if (!(table->lock & 0x10000) && !_InterlockedCompareExchange(&table->lock, 0x10000, 0))
            table->owner = GetCurrentThreadId();
        else
            WaitLock_1404630A0(&table->lock);
        u16 id;
        AddSymbol_140480280(table, &id, symbolName);
        u16 result = id;
        *(volatile u64*)&table->lock = 0;
        self->name = result;
    }
}
}

// @decomp va=0x1403d64a0 symbol=InitTargetMips_1403D64A0 status=cleaned name=InitTargetMips subsys=rendering
extern "C" DECOMP_NOINLINE void InitTargetMips_1403D64A0(Texture* self, const char* name, int width, int height, int mips, int sizeMode, int format, int depthMode, int flags, int options)
{
    SetName(self, name, g_TargetId_1696A9FB0);
    self->sizeMode = sizeMode;
    self->width = width;
    self->height = height;
    self->depthMode = depthMode;
    self->options = options;
    ComputeSize_1403D5E30(self, &width, &height);
    if ((options & 1) && g_Config_141F03730.methods->HDRType(&g_Config_141F03730) == 2)
        format = 24;
    int frames = 1;
    flags |= 0x200100;
    if (depthMode == 2)
        flags |= 0x800000;
    else if (depthMode == 5)
        flags = (flags & ~0x200000) | 0x400000;
    else if (depthMode == 3 || width != g_Width_14D3F7F50 || height != g_Height_14D3F7F54)
    {
        flags |= 0x10000;
        frames = 2;
    }
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(self, width, height, 1, mips, format, flags, frames);
    self->id = 13;
    self->state = 0;
}

// @decomp va=0x1403d6180 symbol=InitRenderTarget_1403D6180 status=cleaned name=InitRenderTarget subsys=rendering
extern "C" DECOMP_NOINLINE void InitRenderTarget_1403D6180(Texture* self, const char* name, int width, int height, int sizeMode, int format, int depthMode, int flags, int options)
{
    SetName(self, name, g_TargetId_1696A9FAC);
    self->sizeMode = sizeMode;
    self->width = width;
    self->height = height;
    self->depthMode = depthMode;
    self->options = options;
    ComputeSize_1403D5E30(self, &width, &height);
    if ((options & 1) && g_Config_141F03730.methods->HDRType(&g_Config_141F03730) == 2)
        format = 24;
    int frames = 1;
    flags |= 0x8100;
    if (depthMode == 2)
        flags |= 0x800000;
    else if (depthMode == 5)
        flags = (flags & ~0x8000) | 0x10000;
    else if (depthMode == 1 || depthMode == 3 || depthMode == 4 || width != g_Width_14D3F7F50 || height != g_Height_14D3F7F54)
    {
        flags |= 0x10000;
        frames = 2;
    }
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(self, width, height, 1, _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)), format, flags, frames);
    self->id = 13;
    self->state = 0;
}
} // namespace src_m3

// --- Merged from zqrd_view.cpp ---
namespace src_m4 {
// Rendering: CMatRenderContext setter for view origin, basis, and projection.

struct RenderVector
{
    float x;
    float y;
    float z;
};
extern "C" RenderVector g_ViewOrigin;
extern "C" RenderVector g_ViewForward;
extern "C" RenderVector g_ViewUp;
extern "C" float g_ViewProjection;
extern "C" u32 g_ViewDirtyFlags;
// @decomp va=0x1403d2100 symbol=SetRenderView_1403D2100 status=cleaned name=CMatRenderContext::SetRenderView subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderView_1403D2100(void*, const RenderVector* origin, const RenderVector* forward, const RenderVector* up, float projection)
{
    g_ViewDirtyFlags |= 4;
    g_ViewOrigin = *origin;
    g_ViewForward = *forward;
    g_ViewUp = *up;
    g_ViewProjection = projection;
}
} // namespace src_m4

// --- Merged from zqsl_converter.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Lock
{
    u64 state;
    FORCEINLINE Lock();
    FORCEINLINE ~Lock();
};
struct SmallString { char* value; char initial; };
struct WideString { wchar_t* value; wchar_t initial; };
struct LocaleInfo
{
    Lock lock;
    SmallString dates, times;
    WideString wideDates, wideTimes;
    SmallString oldName, newName;
};
struct Conversion { int data[11]; };
struct Facet
{
    void** methods;
    int references, pad;
    Conversion conversion;
    FORCEINLINE static void* operator new(size_t bytes, Allocator* memory)
    {
        if (!memory)
            g_Allocator_14D40B538 = memory = CreateAllocator_140462930();
        return memory->Allocate(bytes);
    }
    FORCEINLINE Facet();
};
struct Locale
{
    struct Methods
    {
        void (*Destroy)(Locale*, int);
        void (*AddRef)(Locale*);
        Locale* (*Release)(Locale*);
    }* methods;
    byte pad[0x18];
    int category;
    SmallString name;
};

struct State { unsigned long wc; u16 pendingByte, state; };
struct Converter
{
    void** methods;
    Facet* facet;
    byte gap[8];
    Locale* locale;
    char text[16];
    size_t size, capacity;
    wchar_t wide[8];
    size_t wideSize, wideCapacity;
    State state;
    bool hasState, hasText, hasWide;
    size_t count;
};

extern "C"
{
    extern void* g_ConverterMethods_14135FEA8[];
    extern void* g_BaseMethods_1412E8538[];
    extern void* g_FacetMethods_14135FEB8[];
    extern size_t g_FacetId_1428B1D80;
    extern int g_NextId_1428B1D38;
    void Enter_1411595C8(Lock*, int);
    void Leave_141159648(Lock*);
    Locale* Current_14115F468(bool);
    Locale* Clone_14115F670(Locale*);
    void Add_14115CD64(Locale*, Facet*, size_t);
    void InitInfo_14115F5E8(LocaleInfo*, const char*);
    void FreeInfo_14115F654(LocaleInfo*);
    Conversion* ReadConversion_14115F7A4(Conversion*);
    void sub_140402db0(void**);
}

FORCEINLINE Lock::Lock() { Enter_1411595C8(this, 0); }
FORCEINLINE Lock::~Lock() { Leave_141159648(this); }

static FORCEINLINE void Release(WideString& slot)
{
    if (wchar_t* data = slot.value)
        Memory()->Free(data);
    slot.value = nullptr;
}
static FORCEINLINE void Release(SmallString& slot)
{
    sub_140402db0(reinterpret_cast<void**>(&slot));
}
static FORCEINLINE void InitFacet(Facet* facet)
{
    facet->references = 0;
    facet->methods = g_BaseMethods_1412E8538;
    LocaleInfo info;
    info.dates.value = nullptr;
    info.dates.initial = 0;
    info.times.value = nullptr;
    info.times.initial = 0;
    info.wideDates.value = nullptr;
    info.wideDates.initial = 0;
    info.wideTimes.value = nullptr;
    info.wideTimes.initial = 0;
    info.oldName.value = nullptr;
    info.oldName.initial = 0;
    info.newName.value = nullptr;
    info.newName.initial = 0;
    InitInfo_14115F5E8(&info, "C");
    Conversion temp;
    facet->conversion = *ReadConversion_14115F7A4(&temp);
    FreeInfo_14115F654(&info);
    Release(info.newName);
    Release(info.oldName);
    Release(info.wideTimes);
    Release(info.wideDates);
    Release(info.times);
    Release(info.dates);
}

FORCEINLINE Facet::Facet()
{
    InitFacet(this);
    methods = g_FacetMethods_14135FEB8;
}

static FORCEINLINE void Release(Locale* locale)
{
    if (Locale* last = locale->methods->Release(locale))
        last->methods->Destroy(last, 1);
}
}

// @decomp va=0x140402580 symbol=InitConverter_140402580 status=cleaned name=InitWideStringConverter subsys=rendering
extern "C" DECOMP_NOINLINE Converter* InitConverter_140402580(Converter* self)
{
    self->methods = g_ConverterMethods_14135FEA8;
    self->locale = Current_14115F468(true);
    _ReadWriteBarrier();
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    _ReadWriteBarrier();
    Allocator* memory = g_Allocator_14D40B538;

    self->size = zero;
    self->capacity = 15;
    self->text[0] = 0;
    self->wideSize = 0;
    self->wideCapacity = 7;
    self->wide[0] = 0;
    self->hasState = false;
    self->hasText = false;
    self->hasWide = false;
    Facet* facet = new (memory) Facet;
    self->state = {};
    self->facet = facet;
    Locale* locale = Clone_14115F670(self->locale);
    if (facet)
    {
        if (!g_FacetId_1428B1D80)
        {
            Lock guard;
            if (!g_FacetId_1428B1D80)
                g_FacetId_1428B1D80 = ++g_NextId_1428B1D38;
        }
        Add_14115CD64(locale, facet, g_FacetId_1428B1D80);
        locale->category = 0;
        const char* wildcard = "*";
        if (locale->name.value != wildcard)
        {
            Release(locale->name);
            const char* end = wildcard;
            while (*++end) {}
            size_t bytes = end - wildcard + 1;
            locale->name.value = static_cast<char*>(Memory()->Allocate(bytes));
            if (locale->name.value)
                memcpy(locale->name.value, wildcard, bytes);
        }
    }
    if (self->locale != locale)
    {
        Release(self->locale);
        self->locale = locale;
        locale->methods->AddRef(locale);
    }
    if (locale)
        Release(locale);
    self->count = 0;
    return self;
}
} // namespace src_m5

// --- Merged from zqsp_render.cpp ---
namespace src_m6 {
namespace RenderEntries
{
struct BufferDesc
{
    unsigned width, usage, bind, cpu, misc, stride;
};
struct InitialData
{
    const void* data;
    u64 pitches; // Packed row and depth pitches.
};
struct ViewDesc
{
    unsigned format, dimension, first, count, flags;
};
struct ShaderViewDesc
{
    unsigned format, dimension, first, count, extra[2];
};
struct DeviceMethods
{
    void* reserved[3];
    int (*CreateBuffer)(void*, const BufferDesc*, const InitialData*, void**);
    void* reserved2[3];
    int (*CreateView)(void*, void*, const ShaderViewDesc*, void**);
    int (*CreateWritableView)(void*, void*, const ViewDesc*, void**);
};
struct Device
{
    DeviceMethods* methods;
};
extern "C" Device* g_Device_14D3F7F08;

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE Allocator* Memory()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    return Memory_14D40B538;
}

// Retain dynamic dimensions at the structured-buffer call site under LTCG.
static FORCEINLINE u32 Dimension(u32 value)
{
    _ReadWriteBarrier();
    return value;
}
static DECOMP_NOINLINE void InitTbl_1403F1A10(u32 count, u32 stride, u32, const void* data, void** out, void** staging, void** view, void** writable)
{
    BufferDesc bd = { count * stride, 0, writable ? 0x88u : 8u, 0, 0x40, stride };
    InitialData initial = { data, 0 };
    g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &bd, data ? &initial : nullptr, out);
    if (staging)
    {
        bd.usage = 3;
        bd.bind = 0;
        bd.cpu = 0x20000;
        g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &bd, nullptr, staging);
    }
    ShaderViewDesc desc = { 0, 1, 0, count, 0 };
    ViewDesc uav = { 0, 1, 0, count, 0 };
    if (view)
        g_Device_14D3F7F08->methods->CreateView(g_Device_14D3F7F08, *out, &desc, view);
    if (writable)
        g_Device_14D3F7F08->methods->CreateWritableView(g_Device_14D3F7F08, *out, &uav, writable);
}

struct Entry
{
    u32 x, y, z, offset, count, first, base;
};
struct Buffers
{
    void* data[2];
    void* staging[2];
    void* view[2];
    void* writable[2];
};
static FORCEINLINE void CreateEntries(Entry* entries, void** data, void** staging, void** view)
{
    Device* device = g_Device_14D3F7F08;
    BufferDesc desc;
    desc.width = 128 * sizeof(Entry);
    desc.usage = 0;
    desc.bind = 0x80;
    desc.cpu = 0;
    desc.misc = 0x10;
    desc.stride = 0;
    InitialData initial;
    initial.data = entries;
    static_cast<volatile InitialData&>(initial).pitches = 0;
    static_cast<volatile Device*>(device)->methods->CreateBuffer(device, &desc, &initial, data);
    if (staging)
    {
        desc.usage = 3;
        desc.bind = 0;
        desc.cpu = 0x20000;
        desc.misc = 0x40;
        desc.stride = sizeof(Entry);
        g_Device_14D3F7F08->methods->CreateBuffer(g_Device_14D3F7F08, &desc, nullptr, staging);
    }
    ViewDesc writable;
    writable.format = 42;
    writable.dimension = 1;
    writable.first = 0;
    writable.count = 128 * sizeof(Entry) / 4;
    writable.flags = 0;
    g_Device_14D3F7F08->methods->CreateWritableView(g_Device_14D3F7F08, *data, &writable, view);
}
}
using namespace RenderEntries;

// @decomp va=0x1403f2400 symbol=InitRenderEntries status=cleaned name=sub_1403f2400 subsys=rendering
extern "C" DECOMP_NOINLINE void InitRenderEntries(Buffers* self)
{
    void* data = Memory()->Alloc(128 * 40);
    Clear_14119FFD0(data, 0, 128 * 40);
    auto* entries = static_cast<Entry*>(Memory()->Alloc(128 * sizeof(Entry)));
    Clear_14119FFD0(entries, 0, 128 * sizeof(Entry));
    for (int i = 0; i < 128; ++i)
    {
        entries[i].x = 1;
        entries[i].y = 1;
        entries[i].z = 1;
        entries[i].count = 1;
    }
    InitTbl_1403F1A10(Dimension(128), Dimension(40), 0, data, self->data, self->staging, self->view, self->writable);
    CreateEntries(entries, self->data + 1, self->staging + 1, self->writable + 1);
    Memory()->Free(data);
    Memory()->Free(entries);
}
} // namespace src_m6
