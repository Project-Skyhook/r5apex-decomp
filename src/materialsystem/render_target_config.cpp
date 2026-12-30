// Render target creation, volumetric quality config, blend state, and texture page initialization.
// @decomp-flags /GA

#include "tier0/platform.h"

// --- leaf_batch ---
namespace detail_leaf_batch
{
namespace W10LeafBatch
{

extern "C" u64 g_FormatMasks_1413626D0[];

} // namespace W10LeafBatch

using namespace W10LeafBatch;

// Resolves supported DXGI format capability mask bits for fmtIdx and optionally writes the mode (0..3).
// @decomp va=0x14041b460 symbol=ResolveFormatMask_14041B460 status=cleaned name=ResolveFormatMask subsys=rendering
extern "C" DECOMP_NOINLINE u64 ResolveFormatMask_14041B460(u8 fmtIdx, u32 flags, u32* pOutMode)
{
    u64 mask = 3ULL;
    if (flags & 1)
        mask = 0xf000003ULL;
    if (flags & 2)
    {
        mask |= 0x300ULL;
        if (flags & 4)
            mask |= 0xc00ULL;
    }
    if (flags & 8)
        mask |= 0x7000ULL;
    mask &= g_FormatMasks_1413626D0[fmtIdx];
    if (pOutMode)
    {
        if ((mask & 0xf000000ULL) == 0x9000000ULL)
            *pOutMode = 3;
        else if ((mask & 3ULL) == 2ULL)
            *pOutMode = 1;
        else
            *pOutMode = ((mask & 0x300ULL) == 0x200ULL) ? 2u : 0u;
    }
    return mask;
}
} // namespace detail_leaf_batch

// --- perf_stats ---
namespace detail_perf_stats
{
namespace W10PerfStats
{

struct PerfBucket
{
    double m_dInterval;   // +0x00
    double m_dLastTime;   // +0x08
    double m_dMaxVal;     // +0x10
    bool   m_bReady;      // +0x18
    u8     pad19[0x07];
    double m_dReadyVal;   // +0x20
};
static_assert(sizeof(PerfBucket) == 0x28, "PerfBucket must be 0x28 bytes");

struct PerfRing
{
    u32   m_nHead;        // +0x00
    u32   m_nCount;       // +0x04
    float m_Samples[1024]; // +0x08
};
static_assert(sizeof(PerfRing) == 0x1008, "PerfRing must be 0x1008 bytes");

struct PerfState
{
    double     m_dPeakA;      // +0x00
    double     m_dPeakB;      // +0x08
    PerfBucket m_Buckets[4];  // +0x10..0xaf
    PerfRing   m_Rings[4];    // +0xb0..0x40cf
};

extern "C" float     g_flSampleA_14C1DB0AC;
extern "C" float     g_flSampleB_14C1DB0A4;
extern "C" PerfState g_PerfState_167174590;
extern "C" double    GetTime_140466C00();

FORCEINLINE void UpdateBucket(PerfBucket& b, double val)
{
    if (val > b.m_dMaxVal)
        b.m_dMaxVal = val;
    double deadline = b.m_dInterval + b.m_dLastTime;
    if (GetTime_140466C00() > deadline)
    {
        b.m_dReadyVal = b.m_dMaxVal;
        b.m_bReady = true;
        b.m_dLastTime = GetTime_140466C00();
        b.m_dMaxVal = 0.0;
    }
}

FORCEINLINE void FlushBucketToRing(PerfBucket& b, PerfRing& r)
{
    if (b.m_bReady)
    {
        double v = b.m_dReadyVal;
        b.m_dReadyVal = 0.0;
        b.m_bReady = false;
        r.m_nHead = (r.m_nHead + 1) & 0x3ffu;
        r.m_Samples[r.m_nHead] = (float)v;
        r.m_nCount = r.m_nCount + 1 < 1024 ? r.m_nCount + 1 : 1024;
    }
}

} // namespace W10PerfStats

using namespace W10PerfStats;

// Updates peak values, 4 windowed max-value PerfBuckets, and 1024-sample PerfRing history buffers.
// @decomp va=0x1403c6850 symbol=UpdatePerfHistory_1403C6850 status=cleaned name=UpdatePerfHistory subsys=rendering
extern "C" DECOMP_NOINLINE void UpdatePerfHistory_1403C6850()
{
    double valA = (double)g_flSampleA_14C1DB0AC;
    if (valA > g_PerfState_167174590.m_dPeakA)
        g_PerfState_167174590.m_dPeakA = valA;

    double valB = (double)g_flSampleB_14C1DB0A4;
    if (valB > g_PerfState_167174590.m_dPeakB)
        g_PerfState_167174590.m_dPeakB = valB;

    UpdateBucket(g_PerfState_167174590.m_Buckets[0], valA);
    UpdateBucket(g_PerfState_167174590.m_Buckets[1], valA);
    UpdateBucket(g_PerfState_167174590.m_Buckets[2], valB);
    UpdateBucket(g_PerfState_167174590.m_Buckets[3], valB);

    FlushBucketToRing(g_PerfState_167174590.m_Buckets[0], g_PerfState_167174590.m_Rings[0]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[1], g_PerfState_167174590.m_Rings[1]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[2], g_PerfState_167174590.m_Rings[2]);
    FlushBucketToRing(g_PerfState_167174590.m_Buckets[3], g_PerfState_167174590.m_Rings[3]);
}
} // namespace detail_perf_stats

// --- render_rt_init ---
namespace detail_render_rt_init
{
namespace RenderTargetInit
{

extern "C"
{
extern u32 g_TexGenCount_14D403070;

void AllocTexHandles_140412D40(u16* out, s32 count);
void CreateTex_1404126D0(u16 handle, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a7, u32 a8, u32 flags, const void* initData, s32 a11, const char* name, u8 a13);
}

static FORCEINLINE void CreateTexList(u16* outHandles, s32 count, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a8, u32 a9, u32 flags, const void* initData, s32 a12, const char* name, u8 a14)
{
    ++g_TexGenCount_14D403070;
    if (flags & 0x80)
    {
        flags &= ~0x80u;
    }
    else
    {
        AllocTexHandles_140412D40(outHandles, count);
    }
    for (s32 i = 0; i < count; ++i)
    {
        CreateTex_1404126D0(outHandles[i], w, h, depth, fmt, mip, a8, a9, flags, initData, a12, name, a14);
    }
}

} // namespace RenderTargetInit

using namespace RenderTargetInit;

// Builds dynamic render-target flags, clamps unsupported formats to 0x2A, and allocates/creates a single 2D/3D texture.
// @decomp va=0x140411820 symbol=CreateDynamicRT_140411820 status=cleaned name=CreateDynamicRenderTarget subsys=rendering
extern "C" DECOMP_NOINLINE u16 CreateDynamicRT_140411820(
    u32 fmt, u32 w, u32 h, u32 depth,
    const char* name, u8 bit19, u8 bit20, u8 bit21, u8 bit28, u32 extraFlags)
{
    u32 flags = ((u32)bit19 << 19) + 8;
    flags |= extraFlags;
    if (bit20)
        flags |= (1u << 20);
    if (bit21)
        flags |= (1u << 21);
    if (bit28)
        flags |= (1u << 28);

    bool validFmt = ((u32)(fmt - 0x27) <= 0x0a) || (fmt == 0x47);
    u32 finalFmt = validFmt ? fmt : 0x2a;

    u16 hTex;
    CreateTexList(&hTex, 1, w, h, 1, finalFmt, 1, 0, depth, flags, nullptr, -1, name, 0x16);
    return hTex;
}
} // namespace detail_render_rt_init

// --- render_vol_cfg ---
namespace detail_render_vol_cfg
{
namespace VolumetricConfig
{

struct ConVarInt
{
    u8  pad00[0x6c];
    s32 value;
};

struct MatSysCaps3C
{
    u8  pad00[0x15];
    u8  pad15_lo   : 2;
    u8  volQuality : 2;
    u8  pad15_hi   : 4;
    u8  pad16[0x26];
};
static_assert(sizeof(MatSysCaps3C) == 0x3c, "MatSysCaps3C size");

struct IMaterialSystem
{
    void** vtbl;
};

struct CmdBuf400A80
{
    void* p00;
    u8*   base;
    u32   offset;
};

extern "C"
{
extern IMaterialSystem* g_pMatSys_14D40B378;
extern ConVarInt* g_pVolQuality_1419892B8;
extern u8 g_VolInitDone_14C1DB0DE;
extern void g_Func_14026AA50();
extern void g_Func_1403FFD40();
extern CmdBuf400A80* (*g_BeginCmd_14C1DF318)(void* fn, u32 size, u32 align);
extern void (*g_EndCmd_14C1DF328)(u32 size);

void SyncRender_1403DF090();
}

} // namespace VolumetricConfig

using namespace VolumetricConfig;

// Synchronizes rendering, clamps volumetric quality ConVar to [0, 2], updates material system caps, and queues volumetric init if needed.
// @decomp va=0x140400a80 symbol=UpdateVolumetricQuality_140400A80 status=cleaned name=UpdateVolumetricQuality subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateVolumetricQuality_140400A80()
{
    SyncRender_1403DF090();

    typedef const MatSysCaps3C* (*GetCapsFn)(IMaterialSystem*);
    MatSysCaps3C caps = *((GetCapsFn)g_pMatSys_14D40B378->vtbl[0x180 / 8])(g_pMatSys_14D40B378);

    s32 q = g_pVolQuality_1419892B8->value;
    if (q < 0)
        q = 0;
    else if (q > 2)
        q = 2;

    caps.volQuality = (u8)q;

    typedef void (*SetCapsFn)(IMaterialSystem*, const MatSysCaps3C*);
    ((SetCapsFn)g_pMatSys_14D40B378->vtbl[0x188 / 8])(g_pMatSys_14D40B378, &caps);

    if (!g_VolInitDone_14C1DB0DE && caps.volQuality)
    {
        CmdBuf400A80* buf = g_BeginCmd_14C1DF318((void*)&g_Func_14026AA50, 8, 7);
        *(void**)(buf->base + buf->offset) = (void*)&g_Func_1403FFD40;
        g_EndCmd_14C1DF328(8);
    }
}
} // namespace detail_render_vol_cfg

// --- rend1_big_batch ---
namespace detail_rend1_big_batch
{
namespace GammaRampLoad
{

extern "C"
{
extern s32 (__fastcall* g_GetDeviceGammaRamp_1412961f0)(void* hDC, void* pRamp);
extern float g_GammaRamp_1671fb970[3][256];
extern float g_Inv65535_1415bb250;
extern float g_Inv255_1415bb2d4;
}

} // namespace GammaRampLoad

using namespace GammaRampLoad;

// Reads the device gamma ramp normalized by 1/65535, or initializes a linear 0..1 ramp if unavailable.
// @decomp va=0x140403c30 symbol=LoadGammaRamp_140403C30 status=cleaned name=LoadGammaRamp subsys=rendering
extern "C" DECOMP_NOINLINE s32 LoadGammaRamp_140403C30(void* self, void* hDC)
{
    (void)self;
    u16 ramp[3][256];
    if (g_GetDeviceGammaRamp_1412961f0(hDC, ramp))
    {
        float inv = g_Inv65535_1415bb250;
        for (u32 i = 0; i < 256; ++i)
        {
            g_GammaRamp_1671fb970[0][i] = (float)ramp[0][i] * inv;
            g_GammaRamp_1671fb970[1][i] = (float)ramp[1][i] * inv;
            g_GammaRamp_1671fb970[2][i] = (float)ramp[2][i] * inv;
        }
    }
    else
    {
        float inv = g_Inv255_1415bb2d4;
        for (u32 i = 0; i < 256; ++i)
        {
            float v = (float)i * inv;
            g_GammaRamp_1671fb970[0][i] = v;
            g_GammaRamp_1671fb970[1][i] = v;
            g_GammaRamp_1671fb970[2][i] = v;
        }
    }
    return 0;
}
} // namespace detail_rend1_big_batch

// --- matsys_batch1 ---
namespace detail_matsys_batch1
{
namespace W9Matsys1
{
extern "C" void* Clear_14119FFD0(void*, int, size_t);

struct ID3D11Device
{
    void** vtbl;
};

extern "C" ID3D11Device* g_pD3D11Device_14D3F7F08;

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    s32 BlendEnable;
    s32 SrcBlend;
    s32 DestBlend;
    s32 BlendOp;
    s32 SrcBlendAlpha;
    s32 DestBlendAlpha;
    s32 BlendOpAlpha;
    u8  RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    s32 AlphaToCoverageEnable;
    s32 IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

static_assert(sizeof(D3D11_RENDER_TARGET_BLEND_DESC) == 0x20, "D3D11_RENDER_TARGET_BLEND_DESC must be 0x20 bytes");
static_assert(sizeof(D3D11_BLEND_DESC) == 0x108, "D3D11_BLEND_DESC must be 0x108 bytes");
}
using namespace W9Matsys1;

// Unpacks 8 compact 32-bit render-target blend states and creates the ID3D11BlendState object.
// @decomp va=0x140419ea0 symbol=CreateBlendState_140419EA0 status=cleaned name=CreateD3D11BlendState subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateBlendState_140419EA0(const u32* packed)
{
    D3D11_BLEND_DESC desc;
    Clear_14119FFD0(&desc, 0, sizeof(desc));
    desc.AlphaToCoverageEnable = 0;
    desc.IndependentBlendEnable = 1;

    for (int i = 0; i < 8; ++i)
    {
        u32 v = packed[i];
        desc.RenderTarget[i].BlendEnable = (v >> 1) & 1;
        desc.RenderTarget[i].SrcBlend = ((v >> 2) & 0x1f) + 1;
        desc.RenderTarget[i].DestBlend = ((v >> 7) & 0x1f) + 1;
        desc.RenderTarget[i].BlendOp = ((v >> 12) & 7) + 1;
        desc.RenderTarget[i].SrcBlendAlpha = ((v >> 15) & 0x1f) + 1;
        desc.RenderTarget[i].DestBlendAlpha = ((v >> 20) & 0x1f) + 1;
        desc.RenderTarget[i].BlendOpAlpha = ((v >> 25) & 7) + 1;
        desc.RenderTarget[i].RenderTargetWriteMask = (u8)(v >> 28);
    }

    void* state;
    typedef void (*CreateBlendStateFn)(ID3D11Device*, const D3D11_BLEND_DESC*, void**);
    ((CreateBlendStateFn)g_pD3D11Device_14D3F7F08->vtbl[0xa0 / 8])(g_pD3D11Device_14D3F7F08, &desc, &state);
    return state;
}
} // namespace detail_matsys_batch1

// --- matsys_init414350 ---
namespace detail_matsys_init414350
{
namespace W9Matsys5
{
struct ConVar
{
    u8  pad00[0x6c];
    s32 m_nValue;
};

struct TexEntry
{
    u8    pad00[0x58];
};

struct TexSlot
{
    u8    pad00[0x58];
    void* pad58;
    void* ptr60;
};

extern "C" s32 g_Flag1_14D403220;
extern "C" s32 g_Flag2_14D403224;
extern "C" ConVar* g_pConVar1_141883818;
extern "C" ConVar* g_pConVar2_141880B78;
extern "C" void** g_TexPagesPtr_167200588;
extern "C" void* g_TexPages_167200590[0x410];
extern "C" void* g_PageAlias1_14D3FC190;
extern "C" void* g_PageAlias2_14D3FC198;
extern "C" s16 g_TexBase_141322F68;
extern "C" void* g_InitNames_14130AC70[0x2a];

extern "C" void* AllocPage_140413050(size_t idx);
extern "C" void AllocTex_140412D40(u16* outHandles, s32 count);
}
using namespace W9Matsys5;

// Allocates the 0x410-entry texture page table, caches ConVar settings, and reserves 42 built-in texture slots.
// @decomp va=0x140414350 symbol=InitTexPages_140414350 status=cleaned name=InitTexturePages subsys=rendering
extern "C" DECOMP_NOINLINE void InitTexPages_140414350()
{
    if (!g_Flag1_14D403220)
    {
        g_Flag1_14D403220 = g_pConVar1_141883818->m_nValue;
        g_Flag2_14D403224 = (g_pConVar2_141880B78->m_nValue != 0);
    }

    for (size_t i = 0; i < 0x410; ++i)
        g_TexPages_167200590[i] = AllocPage_140413050(i);

    if (!g_TexPages_167200590[1])
        g_TexPages_167200590[1] = AllocPage_140413050(1);
    g_PageAlias1_14D3FC190 = g_TexPages_167200590[1];

    if (!g_TexPages_167200590[1])
        g_TexPages_167200590[1] = AllocPage_140413050(1);
    g_PageAlias2_14D3FC198 = g_TexPages_167200590[1];

    u16 handles[0x2a];
    AllocTex_140412D40(handles, 0x2a);
    s32 base = g_TexBase_141322F68;
    for (s32 i = 0; i < 0x2a; ++i)
    {
        u32 idx = (u32)((s32)(s16)handles[i] - base);
        *(void**)((u8*)g_TexPagesPtr_167200588[idx >> 7] + (size_t)(idx & 0x7f) * 0x58 + 0x60) = g_InitNames_14130AC70[i];
    }
}
} // namespace detail_matsys_init414350

