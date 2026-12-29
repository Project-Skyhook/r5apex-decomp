// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <cstring>

// --- Merged from matsys_ops_nossa.cpp ---
namespace ag_u0 {
// Material system and rendering utility functions.

// Shared memory allocator interface used by lazy texture resolution.
struct MemAlloc_s3f
{
    struct Vtbl
    {
        void* pad0[5];
        void (*Free)(MemAlloc_s3f*, void*);
    }* vtbl;
};
extern "C" MemAlloc_s3f* g_pMemAlloc2_14D40B538;
extern "C" MemAlloc_s3f* MemAlloc_Get_140462930();

// Shared texture format remapping table and fallback predicate.
extern "C" const s32 g_fmtRemapTable_141361DA0[];

static FORCEINLINE bool IsKeepTextureFormat(s32 fmt)
{
    switch (fmt)
    {
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b:
    case 0x1d: case 0x1f:
    case 0x44:
        return true;
    default:
        return false;
    }
}

// =============================================================================
// 0x1403d1b40: CMatRenderContext::vfunc_116 (289 B)
// =============================================================================
struct QueryRing_3d1b40
{
    void* queries[4];        // +0x00
    s32 result;              // +0x20
    s32 frameId;             // +0x24
    s32 headIdx;             // +0x28
    u8 pending[4];           // +0x2c
    QueryRing_3d1b40* next;  // +0x30
    QueryRing_3d1b40* prev;  // +0x38
};

struct D3DCtxQuery_3d1b40
{
    struct Vtbl
    {
        void* pad0[27];
        void (*Begin)(D3DCtxQuery_3d1b40*, void* query);                                    // +0xd8
        void* pad1;
        s32 (*GetData)(D3DCtxQuery_3d1b40*, void* query, void* data, u32 size, u32 flags);  // +0xe8
    }* vtbl;
};

extern "C" D3DCtxQuery_3d1b40* g_pImmediateCtxQ_14D3F7F10;
extern "C" s32 g_queryFrameId_1635A7130;
extern "C" s32 g_queryStallCount_1696A9FC0;

static FORCEINLINE s32 PollOcclusionQuery(void* query, u32 flags)
{
    u64 data;
    s32 hr = g_pImmediateCtxQ_14D3F7F10->vtbl->GetData(
        g_pImmediateCtxQ_14D3F7F10, query, &data, sizeof(data), flags);
    if (hr == 0)
        return static_cast<s32>(data);
    return (hr == 1) ? -1 : -2;
}

// @decomp va=0x1403d1b40 symbol=CMatRenderContext_vfunc_116 status=cleaned name=CMatRenderContext::vfunc_116 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_116(void* self, QueryRing_3d1b40* ring)
{
    if (!ring)
        return;
    if (ring->next == ring && ring->prev != ring)
        return;
    s32 head = ring->headIdx;
    void* query = ring->queries[head];
    if (!query)
        return;
    if (ring->pending[head])
    {
        s32 res = PollOcclusionQuery(query, 1);
        if (res == -1)
        {
            if (ring->frameId == g_queryFrameId_1635A7130)
                ++g_queryStallCount_1696A9FC0;
            do
            {
                res = PollOcclusionQuery(query, 0);
            } while (res == -1);
        }
        if (res >= 0)
            ring->result = res;
        ring->pending[head] = 0;
    }
    g_pImmediateCtxQ_14D3F7F10->vtbl->Begin(g_pImmediateCtxQ_14D3F7F10, query);
}

// =============================================================================
// 0x1403d8c80 (217 B) - Synchronize texture format with hardware remap table
// =============================================================================
struct TexState_3d8c80
{
    u8 pad00[0x14];
    u32 flags;    // +0x14
    u8 pad18[0xc];
    s32 fmt;      // +0x24
};

struct TexObj_3d8c80
{
    struct Vtbl
    {
        void* pad0[22];
        s32 (*GetFormat)(TexObj_3d8c80*);                 // +0xb0
        void* pad1[21];
        void (*SetFormat)(TexObj_3d8c80*, s32, s32, s32); // +0x160
    }* vtbl;
};

extern "C" s32 g_renderTier_14171A9B4;
extern "C" u8 g_bFmtRemap_14D3F143C;

// @decomp va=0x1403d8c80 symbol=TexState_SyncFormat_1403D8C80 status=cleaned name=sub_1403d8c80 subsys=rendering
extern "C" DECOMP_NOINLINE bool TexState_SyncFormat_1403D8C80(TexState_3d8c80* state, TexObj_3d8c80* tex)
{
    if (g_renderTier_14171A9B4 >= 2 || !g_bFmtRemap_14D3F143C)
        return false;
    bool changed = false;
    s32 oldFmt = state->fmt;
    s32 srcFmt = tex->vtbl->GetFormat(tex);
    s32 newFmt = g_fmtRemapTable_141361DA0[srcFmt];
    if (newFmt != srcFmt && !IsKeepTextureFormat(srcFmt))
    {
        newFmt = 0;
        if ((state->flags & 0x3000u) == 0 && srcFmt == 5)
            newFmt = 5;
    }
    if (oldFmt != newFmt)
    {
        tex->vtbl->SetFormat(tex, newFmt, 0, 0);
        state->fmt = newFmt;
        changed = true;
    }
    return changed;
}

// =============================================================================
// 0x1403d9eb0 (287 B) - Release and recreate texture backing resource
// =============================================================================
struct TexAllocator_3d9eb0
{
    struct Vtbl
    {
        void* pad0[1];
        void (*Register)(TexAllocator_3d9eb0*, void* tex, void* res, const void* rect); // +0x08
        void* pad1[1];
        bool (*HasCustom)(TexAllocator_3d9eb0*);                                         // +0x18
        void* (*GetCustom)(TexAllocator_3d9eb0*);                                        // +0x20
    }* vtbl;
};

struct TexRes_3d9eb0
{
    struct Vtbl
    {
        void* pad0[2];
        void (*Allocate)(TexRes_3d9eb0*, u32 w, u32 h, u32 d, s32 fmt, u32 flags, u32 mips, s32 neg1); // +0x10
    }* vtbl;
};

struct Texture_3d9eb0
{
    u8 pad00[0x14];
    u32 flags;                  // +0x14
    u8 pad18[0x0c];
    s32 fmt;                    // +0x24
    u8 pad28[0x08];
    u16 width;                  // +0x30
    u16 height;                 // +0x32
    u16 depth;                  // +0x34
    u16 pad36;
    u16 mips;                   // +0x38
    u8 pad3a[0x1e];
    TexAllocator_3d9eb0* owner; // +0x58
};

extern "C" void Tex_Release_1403D7080(Texture_3d9eb0* self, s32 a2, s32 a3);
extern "C" TexRes_3d9eb0* TexRes_Alloc_1405A0D00();
extern "C" TexAllocator_3d9eb0* g_pDefaultTexMgr_141986DC8;

// @decomp va=0x1403d9eb0 symbol=Texture_Recreate_1403D9EB0 status=cleaned name=sub_1403d9eb0 subsys=rendering
extern "C" DECOMP_NOINLINE TexRes_3d9eb0* Texture_Recreate_1403D9EB0(Texture_3d9eb0* self)
{
    Tex_Release_1403D7080(self, 0, 0);
    if (self->flags & 0x1000000u)
        return nullptr;
    TexRes_3d9eb0* res;
    if (self->owner && self->owner->vtbl->HasCustom(self->owner))
        res = reinterpret_cast<TexRes_3d9eb0*>(self->owner->vtbl->GetCustom(self->owner));
    else
        res = TexRes_Alloc_1405A0D00();
    s32 srcFmt = self->fmt;
    s32 fmt = g_fmtRemapTable_141361DA0[srcFmt];
    if (fmt != srcFmt && !IsKeepTextureFormat(srcFmt))
    {
        fmt = 0;
        if ((self->flags & 0x3000u) == 0 && srcFmt == 5)
            fmt = 5;
    }
    res->vtbl->Allocate(res, self->width, self->height, self->depth, fmt, self->flags, self->mips, -1);
    if (self->owner)
    {
        s32 rect[4] = { 0, 0, self->width, self->height };
        self->owner->vtbl->Register(self->owner, self, res, rect);
    }
    else
    {
        s32 f = self->fmt;
        if (f != 0x18 && static_cast<u32>(f - 0x1b) > 4u)
            g_pDefaultTexMgr_141986DC8->vtbl->Register(g_pDefaultTexMgr_141986DC8, self, res, nullptr);
    }
    return res;
}

// =============================================================================
// 0x1404022f0 (282 B) - Create D3D11 device and retrieve DXGI factory
// =============================================================================
struct ID3DDev_4022f0
{
    struct Vtbl { s32 (*QueryInterface)(void*, const void* iid, void** out); }* vtbl;
};

struct IDXGIObj_4022f0
{
    struct Vtbl { void* pad0[6]; s32 (*GetParent)(void*, const void* iid, void** out); }* vtbl;
};

extern "C" void* g_pLogTarget_14D40B300;
extern "C" u8 g_defaultLog_141F0EC60[];
extern "C" s32 g_initCount_14D40B2D4;
extern "C" void* g_hWindow_14D40B390;
extern "C" void* g_pAdapter_1671FB920;
extern "C" ID3DDev_4022f0* g_pD3DDevice_14D3F7F08;
extern "C" void* g_pImmediateCtx_14D3F7F10;
extern "C" IDXGIObj_4022f0* g_pDXGIDev_14D3F7F00;
extern "C" void* g_pDXGIFactory_14D3F7EF8;
extern "C" const u8 g_IID_IDXGIDevice_14135FE90[16];
extern "C" const u8 g_IID_IDXGIAdapter_14135FE58[16];
extern "C" const u8 g_IID_IDXGIFactory_14135FE80[16];
extern "C" __declspec(dllimport) s32 D3D11CreateDevice(
    void* pAdapter, s32 driverType, void* software, u32 flags, const s32* pLevels, u32 numLevels,
    u32 sdkVersion, void** ppDevice, s32* pFeatureLevel, void** ppContext);
extern "C" __declspec(dllimport) s32 MessageBoxA(void* hWnd, const char* text, const char* caption, u32 type);
extern "C" bool Render_PostDeviceInit_140401D80();

// @decomp va=0x1404022f0 symbol=Render_CreateD3DDevice_1404022F0 status=cleaned name=sub_1404022f0 subsys=rendering
extern "C" DECOMP_NOINLINE bool Render_CreateD3DDevice_1404022F0(void* featureLevelArg)
{
    void* logTarget = g_pLogTarget_14D40B300;
    void* defLog = g_defaultLog_141F0EC60;
    if (logTarget)
        defLog = logTarget;
    ++g_initCount_14D40B2D4;
    g_pLogTarget_14D40B300 = defLog;
    g_pAdapter_1671FB920 = nullptr;
    if (!g_hWindow_14D40B390)
        return false;
    void* ctx;
    s32 hr = D3D11CreateDevice(
        nullptr, 1, nullptr, 0, nullptr, 0, 7,
        reinterpret_cast<void**>(&g_pD3DDevice_14D3F7F08), reinterpret_cast<s32*>(&featureLevelArg), &ctx);
    g_pImmediateCtx_14D3F7F10 = ctx;
    if (hr < 0)
        return false;
    if (static_cast<s32>(reinterpret_cast<uintptr_t>(featureLevelArg)) < 0xb000)
    {
        MessageBoxA(
            nullptr,
            "The video device failed to initialize because it doesn't support the required features.\nThis game requires a DirectX 11.0 feature level video card.",
            "Startup Failure",
            0);
        return false;
    }
    if (g_pD3DDevice_14D3F7F08->vtbl->QueryInterface(
            g_pD3DDevice_14D3F7F08, g_IID_IDXGIDevice_14135FE90, reinterpret_cast<void**>(&g_pDXGIDev_14D3F7F00)) < 0)
        return false;
    IDXGIObj_4022f0* adapter;
    if (g_pDXGIDev_14D3F7F00->vtbl->GetParent(
            g_pDXGIDev_14D3F7F00, g_IID_IDXGIAdapter_14135FE58, reinterpret_cast<void**>(&adapter)) < 0)
        return false;
    if (adapter->vtbl->GetParent(
            adapter, g_IID_IDXGIFactory_14135FE80, &g_pDXGIFactory_14D3F7EF8) < 0)
        return false;
    return Render_PostDeviceInit_140401D80() != false;
}

// =============================================================================
// 0x140407bc0 (242 B) - End frame query, flip buffer slot, wait on fence
// =============================================================================
struct D3DCtxEnd_407bc0
{
    struct Vtbl
    {
        void* pad0[28];
        void (*End)(D3DCtxEnd_407bc0*, void* query); // +0xe0
    }* vtbl;
};

struct CVarInt_407bc0 { u8 pad00[0x6c]; s32 value; };

extern "C" D3DCtxEnd_407bc0* g_pImmediateCtxEnd_14D3F7F10;
extern "C" void* g_frameQueries_1671FC660[];
extern "C" u32 g_frameBufIdx_1671FC768;
extern "C" CVarInt_407bc0* g_pNoFlipA_1419898F8;
extern "C" CVarInt_407bc0* g_pNoFlipB_141989718;
extern "C" CVarInt_407bc0* g_pWaitEnabled_141985C88;
extern "C" CVarInt_407bc0* g_pWaitInfinite_141F075A8;
extern "C" bool FrameFence_Ready_140407AE0(void* ctx);
extern "C" bool WaitForPred_14045BAC0(bool (*pred)(void*), void* ctx, s64 mask, s64 infinite);
extern "C" __declspec(dllimport) s32 QueryPerformanceCounter(s64* lpPerformanceCount);
extern "C" s64 g_qpcStart_1671FC7D0;
extern "C" s64 g_qpcDelta_1671FC7D8;
extern "C" u32 g_frameStatSrc_1671FC8C0;
extern "C" u32 g_frameStatDst_1671FC8C4;

// @decomp va=0x140407bc0 symbol=Render_EndFrameFence_140407BC0 status=cleaned name=sub_140407bc0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_EndFrameFence_140407BC0()
{
    g_pImmediateCtxEnd_14D3F7F10->vtbl->End(g_pImmediateCtxEnd_14D3F7F10, g_frameQueries_1671FC660[g_frameBufIdx_1671FC768]);
    if (!g_pNoFlipA_1419898F8->value && !g_pNoFlipB_141989718->value)
        g_frameBufIdx_1671FC768 = 1 - g_frameBufIdx_1671FC768;
    if (!FrameFence_Ready_140407AE0(nullptr))
    {
        if (!g_pWaitEnabled_141985C88->value)
        {
            _mm_pause();
        }
        else if (!WaitForPred_14045BAC0(FrameFence_Ready_140407AE0, nullptr, -1, g_pWaitInfinite_141F075A8->value ? -1 : 0))
        {
            do
            {
                if (FrameFence_Ready_140407AE0(nullptr))
                    break;
                _mm_pause();
            } while (!WaitForPred_14045BAC0(FrameFence_Ready_140407AE0, nullptr, -1, g_pWaitInfinite_141F075A8->value ? -1 : 0));
        }
    }
    s64 now;
    QueryPerformanceCounter(&now);
    g_qpcDelta_1671FC7D8 = now - g_qpcStart_1671FC7D0;
    g_frameStatDst_1671FC8C4 = g_frameStatSrc_1671FC8C0;
}

// =============================================================================
// 0x140409230 (157 B) - Sum packed vertex/shader bit-widths over descriptor
// =============================================================================
// @decomp va=0x140409230 symbol=BitWidth_Sum_140409230 status=cleaned name=sub_140409230 subsys=rendering
extern "C" DECOMP_NOINLINE u32 BitWidth_Sum_140409230(u64 val)
{
    u32 sum = (static_cast<u32>(static_cast<s32>(0x02132100) >> static_cast<u8>(((val >> 10) & 0x1cu) + 2)) & 0xcu)
            + (static_cast<u32>(0x0960174006301300ull >> static_cast<u8>(((val >> 6) & 0x3cu) + 2)) & 0x3cu)
            + (static_cast<u32>(val >> 3) & 8u)
            + (static_cast<u32>(val >> 2) & 4u)
            + ((static_cast<u32>(val) * static_cast<u32>(-4)) & 0xcu);

    u64 hi = val >> 24;
    while (hi)
    {
        u8 nib = static_cast<u8>(hi) & 0xfu;
        hi >>= 4;
        u8 sh = nib + static_cast<u8>(nib * 2);
        sum += static_cast<u32>(static_cast<s32>(0x48a31a20) >> sh) & 0x1cu;
    }
    return sum;
}

// =============================================================================
// 0x14041d120 (251 B) & 0x14041d220 (250 B) - Lazy-bind material texture fields
// =============================================================================
struct TexFieldDesc_41d220
{
    u16 pad0;
    u16 offset;
    u8 type;
    u8 flags; // bit 7 = pending load
};

struct TexTable_41d220
{
    TexFieldDesc_41d220* fields;
    u8* base;
};

struct TexOwner_41d220
{
    TexTable_41d220* table; // +0x00
    u8 pad08[0x0c];
    u32 texFlags;           // +0x14
};

struct ITexture_41d220
{
    struct Vtbl
    {
        void* pad0[14];
        void (*Bind)(ITexture_41d220*, s32); // +0x70
    }* vtbl;
};

struct TexMgr_41d220
{
    struct Vtbl
    {
        ITexture_41d220* (*FindTexA)(TexMgr_41d220*, const char* name, u32 flags, u32 zero, u32 param); // +0x00
        ITexture_41d220* (*FindTexB)(TexMgr_41d220*, const char* name, u32 flags, u32 param);           // +0x08
    }* vtbl;
};

extern "C" ITexture_41d220* g_pFallbackTex_14C1DF3A8;
extern "C" TexMgr_41d220 g_texMgr_141985E20;

// @decomp va=0x14041d120 symbol=TexField_ResolveA_14041D120 status=cleaned name=sub_14041d120 subsys=rendering
extern "C" DECOMP_NOINLINE void TexField_ResolveA_14041D120(TexOwner_41d220* self, s32 idx, u32 param, bool useFallback)
{
    TexTable_41d220* tbl = self->table;
    TexFieldDesc_41d220* f = &tbl->fields[idx];
    void** slot = reinterpret_cast<void**>(tbl->base + f->offset);
    if (!(f->flags & 0x80u))
    {
        if (!*slot && useFallback)
        {
            ITexture_41d220* fb = g_pFallbackTex_14C1DF3A8;
            *slot = fb;
            fb->vtbl->Bind(fb, -1);
        }
        return;
    }
    f->flags &= 0x7fu;
    char* name = reinterpret_cast<char*>(*slot);
    if (name && name[0])
    {
        ITexture_41d220* tex = g_texMgr_141985E20.vtbl->FindTexA(&g_texMgr_141985E20, name, self->texFlags, 0, param);
        *slot = tex;
        tex->vtbl->Bind(tex, -1);
        MemAlloc_s3f* alloc = g_pMemAlloc2_14D40B538;
        if (!alloc)
        {
            alloc = MemAlloc_Get_140462930();
            g_pMemAlloc2_14D40B538 = alloc;
        }
        alloc->vtbl->Free(alloc, name);
        return;
    }
    *slot = nullptr;
    if (useFallback)
    {
        ITexture_41d220* fb = g_pFallbackTex_14C1DF3A8;
        *slot = fb;
        fb->vtbl->Bind(fb, -1);
    }
}

// @decomp va=0x14041d220 symbol=TexField_ResolveB_14041D220 status=cleaned name=sub_14041d220 subsys=rendering
extern "C" DECOMP_NOINLINE void TexField_ResolveB_14041D220(TexOwner_41d220* self, s32 idx, s32 unused, bool useFallback)
{
    TexTable_41d220* tbl = self->table;
    TexFieldDesc_41d220* f = &tbl->fields[idx];
    void** slot = reinterpret_cast<void**>(tbl->base + f->offset);
    if (!(f->flags & 0x80u))
    {
        if (!*slot && useFallback)
        {
            ITexture_41d220* fb = g_pFallbackTex_14C1DF3A8;
            *slot = fb;
            fb->vtbl->Bind(fb, -1);
        }
        return;
    }
    f->flags &= 0x7fu;
    char* name = reinterpret_cast<char*>(*slot);
    if (name && name[0])
    {
        ITexture_41d220* tex = g_texMgr_141985E20.vtbl->FindTexB(&g_texMgr_141985E20, name, self->texFlags, 16);
        *slot = tex;
        tex->vtbl->Bind(tex, -1);
        MemAlloc_s3f* alloc = g_pMemAlloc2_14D40B538;
        if (!alloc)
        {
            alloc = MemAlloc_Get_140462930();
            g_pMemAlloc2_14D40B538 = alloc;
        }
        alloc->vtbl->Free(alloc, name);
        return;
    }
    *slot = nullptr;
    if (useFallback)
    {
        ITexture_41d220* fb = g_pFallbackTex_14C1DF3A8;
        *slot = fb;
        fb->vtbl->Bind(fb, -1);
    }
}

// =============================================================================
// 0x1404313f0 (354 B) - Pre-multiply an array of 3x4 matrices in place (SSE)
// =============================================================================
struct Mat3x4_4313f0 { __m128 row[3]; };

// @decomp va=0x1404313f0 symbol=Mat3x4_BatchPreMul_1404313F0 status=cleaned name=sub_1404313f0 subsys=rendering
extern "C" DECOMP_NOINLINE void Mat3x4_BatchPreMul_1404313F0(Mat3x4_4313f0* out, u32 count, const Mat3x4_4313f0* xf)
{
    if (!count)
        return;
    __m128 r0 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(&xf->row[0])));
    __m128 r1 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(&xf->row[1])));
    __m128 r2 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(&xf->row[2])));
    __m128 r0x = _mm_shuffle_ps(r0, r0, 0x00), r0y = _mm_shuffle_ps(r0, r0, 0x55), r0z = _mm_shuffle_ps(r0, r0, 0xaa);
    __m128 r1x = _mm_shuffle_ps(r1, r1, 0x00), r1y = _mm_shuffle_ps(r1, r1, 0x55), r1z = _mm_shuffle_ps(r1, r1, 0xaa);
    __m128 r2x = _mm_shuffle_ps(r2, r2, 0x00), r2y = _mm_shuffle_ps(r2, r2, 0x55), r2z = _mm_shuffle_ps(r2, r2, 0xaa);
    Mat3x4_4313f0* end = out + count;
    for (; out < end; ++out)
    {
        __m128 m0 = _mm_mul_ps(out->row[0], r0x);
        __m128 m1 = _mm_mul_ps(out->row[1], r0y);
        __m128 m2 = _mm_mul_ps(out->row[2], r0z);
        __m128 a0 = out->row[0], a1 = out->row[1], a2 = out->row[2];
        out->row[0] = _mm_add_ps(_mm_add_ps(m0, m1), m2);
        out->row[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(a1, r1y), _mm_mul_ps(a0, r1x)), _mm_mul_ps(a2, r1z));
        out->row[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(a1, r2y), _mm_mul_ps(a0, r2x)), _mm_mul_ps(a2, r2z));
    }
}

// =============================================================================
// 0x14043cca0 (323 B) - Resolve and patch hash references in a command batch
// =============================================================================
struct HashEntry_43cca0 { u64 key; u64 pad08; u64 value; u64 pad18; };
struct PatchPair_43cca0 { u32 baseIdx; u32 offset; };
struct PatchBatch_43cca0 { u64 tag; u8 pad08[0x30]; u32 firstPatch; u32 pad3c; u32 patchCount; };
struct LogEntry_43cca0 { u64 key; u64 tag; };
struct PatchLog_43cca0 { u32 count; u32 pad04; LogEntry_43cca0 entries[1]; };
struct KeySlot50_43cca0 { u64 key; u8 pad08[0x48]; };
struct PatchCtx_43cca0
{
    u8 pad00[0x578];
    u32 slotId;
    u32 pad57c;
    u32* keyMap;
    u8** bases;
    u8 pad590[0x38];
    KeySlot50_43cca0* keys;
    PatchPair_43cca0* pairs;
    u8 pad5d8[0x2a0];
    u32 keyCount;
};
extern "C" u8 g_hashTableBase_16723FB30[];

// @decomp va=0x14043cca0 symbol=PatchBatch_ResolveHashes_14043CCA0 status=cleaned name=sub_14043cca0 subsys=rendering
extern "C" DECOMP_NOINLINE void PatchBatch_ResolveHashes_14043CCA0(PatchCtx_43cca0* ctx, PatchBatch_43cca0* batch)
{
    u64 slot = ctx->slotId & 0x1ffu;
    PatchLog_43cca0* log = *reinterpret_cast<PatchLog_43cca0**>(g_hashTableBase_16723FB30 + 0xb01090 + slot * 0xb8);
    PatchPair_43cca0* pairs = ctx->pairs + batch->firstPatch;
    u64 count = batch->patchCount;
    HashEntry_43cca0* table = reinterpret_cast<HashEntry_43cca0*>(g_hashTableBase_16723FB30 + 0x1000);
    for (u64 i = 0; i < count; ++i)
    {
        u32 baseIdx = pairs[i].baseIdx;
        u64* dst = reinterpret_cast<u64*>(ctx->bases[baseIdx] + pairs[i].offset);
        u64 key = *dst;
        u32 idx = static_cast<u32>(_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&log->count), 1));
        log->entries[idx].key = key;
        log->entries[idx].tag = batch->tag;

        u32 h = static_cast<u32>(key) & 0x3ffffu;
        for (;;)
        {
            u64 cur = table[h].key;
            if (cur == key)
                break;
            if (cur == 2)
            {
                u64 kc = ctx->keyCount;
                for (u64 k = 0; k < kc; ++k)
                {
                    if (ctx->keys[k].key == key)
                    {
                        h = ctx->keyMap[k];
                        goto found;
                    }
                }
            }
            h = (h + 1u) & 0x3ffffu;
        }
    found:
        *dst = table[h].value;
    }
}
} // namespace ag_u0

// --- Merged from matsys_ops_nossa_2.cpp ---
namespace ag_u1 {
// CMatQueuedRenderContext command enqueuer helper.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct CmdBuf_w3e_rn {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct Data24_w3e_rn {
    u64 words[3];
};

struct Rect_w3e_rn {
    int x, y, w, h;
};

struct Method_w3e_rn {
    void (*call)();
    int offset;
};

extern "C" {
    CmdBuf_w3e_rn* Reserve_w3e_rn(void(*)(CmdBuf_w3e_rn*), u32, u32);
    void Commit_w3e_rn(u32);
    Rect_w3e_rn* AllocRect_w3e_rn(u32, u32);
    void Dispatch_w3e_rn();
    void Play_w3e_rn(CmdBuf_w3e_rn*);
}

// @decomp va=0x1403ce170 size=246 status=cleaned symbol=CMatQueuedRenderContext_vfunc91_w3e
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc91_w3e(
    void* self, const Data24_w3e_rn* input, void* target, int slot, int idx, const Rect_w3e_rn* rect, int extra) {
    struct Cmd {
        Method_w3e_rn method;
        void* ctx;
        Data24_w3e_rn data;
        void* target;
        int slot;
        int idx;
        Rect_w3e_rn* rect;
        int extra;
    };
    static_assert(sizeof(Cmd) == 0x50, "Cmd size");

    alignas(16) Data24_w3e_rn data = *input;
    Method_w3e_rn method;
    method.call = Dispatch_w3e_rn;
    method.offset = 0;
    Rect_w3e_rn* copy = nullptr;
    if (rect) {
        u32 zero;
        _addcarry_u32(0, 0, 0, &zero);
        copy = AllocRect_w3e_rn(zero + sizeof(Rect_w3e_rn), zero + alignof(Rect_w3e_rn));
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    u32 sz;
    _addcarry_u32(0, sizeof(Cmd), 0, &sz);
    CmdBuf_w3e_rn* buf = Reserve_w3e_rn(Play_w3e_rn, sz, sz - 0x49);
    u64 addr;
    _addcarry_u64(0, buf->writeOffset, reinterpret_cast<u64>(buf->data), &addr);
    Cmd* cmd = reinterpret_cast<Cmd*>(addr);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->data = data;
    cmd->target = target;
    cmd->slot = slot;
    cmd->idx = idx;
    cmd->rect = copy;
    cmd->extra = extra;
    Commit_w3e_rn(sizeof(Cmd));
}
} // namespace ag_u1

// --- Merged from matsys_ops_nossa_3.cpp ---
namespace ag_u2 {
// Rendering fixed-array slot allocator and queued render context range reset.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct RFixedArray_w3g_rs {
    u32 freeHead;
    u32 freeTail;
    u32 stride;
    u32 capacity;
    u8* data;
    u32 count;
};

struct QueuedRange_w3g_rs {
    u64 end;
    u64 cap;
    u64 pad10;
    u64 start;
    u8 pad20[0x11];
    u8 flag31;
    u8 pad32[0x0e];
    s64 threshold;
    u8 pad48[0x18];
    u64 extra;
};

extern "C" {
extern s32 g_QrZero_w3g_rs;
extern s32 g_QrIdx_w3g_rs;
extern QueuedRange_w3g_rs g_QueuedRanges_w3g_rs[];
void __fastcall QrOverflow_w3g_rs(QueuedRange_w3g_rs* r, u64 target);
}

// @decomp va=0x1404363f0 size=95 status=cleaned symbol=RFixedArray_FindSlot_w3g
extern "C" DECOMP_NOINLINE u32 RFixedArray_FindSlot_w3g(RFixedArray_w3g_rs* self) {
    u32 cap = self->capacity;
    unsigned long bitIdx;
    u32 bits;
    if (_BitScanReverse(&bitIdx, cap - 1)) {
        bits = bitIdx + 1;
    } else {
        bits = 0;
    }
    u32 mask = (1u << (bits + 1)) - 1;
    u32 head = self->freeHead;
    if (head == cap) {
        return 0xffffffffu;
    }
    u32* slot = reinterpret_cast<u32*>(self->data + self->stride * head);
    u32 val = *slot;
    u32 res = (val & ~mask) | head;
    u32 next = val & mask;
    self->freeHead = next;
    if (next == cap) {
        self->freeTail = cap;
    }
    ++self->count;
    return res;
}

// @decomp va=0x1403d24d0 size=116 status=cleaned symbol=CMatQueuedRenderContext_vfunc196_w3g
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc196_w3g(void* self, bool flip) {
    (void)self;
    g_QrZero_w3g_rs = 0;
    s32 idx = flip ? (1 - g_QrIdx_w3g_rs) : g_QrIdx_w3g_rs;
    if (flip) {
        g_QrIdx_w3g_rs = idx;
    }
    QueuedRange_w3g_rs* r = &g_QueuedRanges_w3g_rs[idx];
    u64 start = r->start;
    if (start != 0 && start < r->cap) {
        s64 diff = static_cast<s64>(r->end - start);
        if (start <= r->end) {
            r->end = start;
            if (diff > r->threshold && r->flag31 == 0) {
                u64 target = r->extra + start;
                if (start > target) {
                    target = start;
                }
                QrOverflow_w3g_rs(r, target);
            }
        }
    }
}
} // namespace ag_u2

// --- Merged from matsys_ops_nossa_4.cpp ---
namespace ag_u3 {
// materialsystem: CMatQueuedRenderContext draw command enqueuers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace QCtxW3K {

struct CmdBuf {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

struct Data24 {
    u64 words[3];
};

struct Data12 {
    u32 words[3];
};

struct Rect {
    s32 x, y, w, h;
};

struct Method {
    void (*call)();
    s32 offset;
};

extern "C" {
CmdBuf* __fastcall Reserve_1403DE660_w3kq(void(*play)(CmdBuf*), u32 size, u32 align);
void __fastcall Commit_1403DF1B0_w3kq(u32 size);
void* __fastcall AllocTemp_1403DE730_w3kq(u32 size, u32 align);
void Play_89_w3kq(CmdBuf*);
void Play_90_w3kq(CmdBuf*);
void Play_93_w3kq(CmdBuf*);
void Dispatch_89_w3kq();
void Dispatch_90_w3kq();
void Dispatch_93_w3kq();

extern u8* g_poolBase_14C1DF380_w3kq;
extern u64 g_poolSize_14C1DF388_w3kq;
}

template <typename Cmd>
static __forceinline Cmd* AllocCmd(void(*play)(CmdBuf*)) {
    u32 sz;
    _addcarry_u32(0, sizeof(Cmd), 0, &sz);
    CmdBuf* buf = Reserve_1403DE660_w3kq(play, sz, sz - (sizeof(Cmd) - 7));
    u64 addr;
    _addcarry_u64(0, buf->writeOffset, reinterpret_cast<u64>(buf->data), &addr);
    return reinterpret_cast<Cmd*>(addr);
}

} // namespace QCtxW3K

using namespace QCtxW3K;

// @decomp va=0x1403cdfd0 size=165 status=cleaned symbol=CMatQueuedRenderContext_vfunc89_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc89_w3k(void* self, const Data24* a, const Data12* b) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
    };
    static_assert(sizeof(Cmd) == 0x40, "Cmd size");

    alignas(16) Data12 db = *b;
    alignas(16) Data24 da = *a;
    Method method;
    method.call = Dispatch_89_w3kq;
    method.offset = 0;

    Cmd* cmd = AllocCmd<Cmd>(Play_89_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}

// @decomp va=0x1403ce080 size=235 status=cleaned symbol=CMatQueuedRenderContext_vfunc90_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc90_w3k(
    void* self, const Data24* a, const Data12* b, const Rect* rect, s32 extra) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
        Rect* rect;
        s32 extra;
        u32 pad4C;
    };
    static_assert(sizeof(Cmd) == 0x50, "Cmd size");

    alignas(16) Data12 db = *b;
    alignas(16) Data24 da = *a;
    Method method;
    method.call = Dispatch_90_w3kq;
    method.offset = 0;
    Rect* copy = nullptr;
    if (rect) {
        u32 zero;
        _addcarry_u32(0, 0, 0, &zero);
        copy = static_cast<Rect*>(AllocTemp_1403DE730_w3kq(zero + sizeof(Rect), zero + alignof(Rect)));
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    Cmd* cmd = AllocCmd<Cmd>(Play_90_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    cmd->rect = copy;
    cmd->extra = extra;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}

// @decomp va=0x1403ce350 size=356 status=cleaned symbol=CMatQueuedRenderContext_vfunc93_w3k
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc93_w3k(
    void* self, const Data24* a, const Data12* b, const Rect* rect, void* arr, u32 count) {
    struct Cmd {
        Method method;
        void* ctx;
        Data24 a;
        Data12 b;
        u32 pad3C;
        Rect* rect;
        void* arr;
        u32 count;
        u32 pad54;
    };
    static_assert(sizeof(Cmd) == 0x58, "Cmd size");

    alignas(16) Data12 db = *b;
    Method method;
    method.call = Dispatch_93_w3kq;
    method.offset = 0;
    alignas(16) Data24 da = *a;

    void* arrCopy;
    if (arr && static_cast<u64>(static_cast<u8*>(arr) - g_poolBase_14C1DF380_w3kq) >= g_poolSize_14C1DF388_w3kq) {
        if (count) {
            arrCopy = AllocTemp_1403DE730_w3kq(count * 0xd0u, 0x10);
            std::memcpy(arrCopy, arr, static_cast<u64>(count) * 0xd0u);
        } else {
            arrCopy = nullptr;
        }
    } else {
        arrCopy = arr;
    }

    Rect* rectCopy = nullptr;
    if (rect) {
        rectCopy = static_cast<Rect*>(AllocTemp_1403DE730_w3kq(sizeof(Rect), alignof(Rect)));
        rectCopy->x = rect->x;
        rectCopy->y = rect->y;
        rectCopy->w = rect->w;
        rectCopy->h = rect->h;
    }

    Cmd* cmd = AllocCmd<Cmd>(Play_93_w3kq);
    std::memset(cmd, 0, sizeof(Cmd));
    cmd->method = method;
    cmd->ctx = self;
    cmd->a = da;
    cmd->b = db;
    cmd->rect = rectCopy;
    cmd->arr = arrCopy;
    cmd->count = count;
    Commit_1403DF1B0_w3kq(sizeof(Cmd));
}
} // namespace ag_u3
