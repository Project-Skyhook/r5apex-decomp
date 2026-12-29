// Rendering subsystem (materialsystem) - small function exact-match units (< 400 B).
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// =============================================================================
// 0x1403f5920: AdjustHeap_1403F5920 (377 B)
// Sift-down / sift-up heap adjustment over 0x44-byte elements keyed at +0x40.
// =============================================================================
struct HeapItem_3f5920
{
    u8 data[0x40];
    u32 key;
};
static_assert(sizeof(HeapItem_3f5920) == 0x44, "HeapItem_3f5920");

// @decomp va=0x1403f5920 symbol=AdjustHeap_1403F5920 status=cleaned name=AdjustHeap_1403F5920 subsys=rendering
extern "C" DECOMP_NOINLINE void AdjustHeap_1403F5920(
    HeapItem_3f5920* first, s64 hole, s64 bottom, const HeapItem_3f5920* val)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 maxSq = (bottom - 1) >> 1;
    while (idx < maxSq)
    {
        idx = 2 * idx + 2;
        if (first[idx - 1].key < first[idx].key)
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == maxSq && bottom % 2 == 0)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && first[parent].key > val->key; parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *val;
}

// =============================================================================
// 0x1403c4b70: Render_UpdateFrameTimeBuckets_1403C4B70 (307 B)
// Updates 5-bucket frame-time histogram from a 512-entry timing ring buffer.
// =============================================================================
struct RingTimes_3C4B70
{
    u8 pad_00[0x1000];
    f64 times[512];   // +0x1000
    u8 pad_2000[0x200c];
    s32 curIdx;       // +0x400c
    u8 pad_4010[0x10];
};
struct RingCtx_3C4B70
{
    struct Vtbl
    {
        void* pad0[137];
        void (*GetTimes)(RingCtx_3C4B70*, RingTimes_3C4B70* out); // +0x448
    }* vtbl;
};

extern "C" u8 g_bBucketsInit_1696A9F9C;
extern "C" u8 g_bResetBuckets_14C1DB061;
extern "C" u8 g_bBucketsEnabled_14C1DB060;
extern "C" u8 g_bBucketDirty_14C1DB063;
extern "C" u64 g_bucketCounts_1699EEE60[5];
extern "C" u64 g_bucketTotal_1696A9F90;

// @decomp va=0x1403c4b70 symbol=Render_UpdateFrameTimeBuckets_1403C4B70 status=cleaned name=Render_UpdateFrameTimeBuckets_1403C4B70 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateFrameTimeBuckets_1403C4B70(RingCtx_3C4B70* self)
{
    f64 thresh[5] = { 1.0, 1.25, 1.5, 2.0, 10000.0 };
    if (!g_bBucketsInit_1696A9F9C || g_bResetBuckets_14C1DB061)
    {
        g_bBucketsInit_1696A9F9C = 1;
        g_bResetBuckets_14C1DB061 = 0;
        g_bucketCounts_1699EEE60[0] = 0;
        g_bucketCounts_1699EEE60[1] = 0;
        g_bucketCounts_1699EEE60[2] = 0;
        g_bucketCounts_1699EEE60[3] = 0;
        g_bucketCounts_1699EEE60[4] = 0;
        g_bucketTotal_1696A9F90 = 0;
    }
    if (g_bBucketsEnabled_14C1DB060)
    {
        RingTimes_3C4B70 data;
        self->vtbl->GetTimes(self, &data);
        s32 cur = data.curIdx & 0x1ff;
        f64 dt = (data.times[cur] - data.times[(cur - 4) & 0x1ff]) * 0.25;
        ++g_bucketTotal_1696A9F90;
        for (size_t i = 0; i < 5; ++i)
        {
            if (thresh[i] * 0.017 > dt)
            {
                ++g_bucketCounts_1699EEE60[i];
                break;
            }
        }
    }
    g_bBucketDirty_14C1DB063 = 0;
}

// =============================================================================
// 0x140401960: codecvt::vfunc_6 (do_in) (232 B)
// Converts narrow multibyte sequence to wide characters using stored facet state.
// =============================================================================
struct Cvtvec_401BF0
{
    u8 data[0x20];
};
struct Codecvt_401BF0
{
    u8 pad_00[0x10];
    Cvtvec_401BF0 m_cvt; // +0x10
};

extern "C" s32 Mbrtowc_1411593A8(u16* pwc, const char* s, size_t n, u64* pst, const Cvtvec_401BF0* pcvt);

// @decomp va=0x140401960 symbol=codecvt_vfunc_6 status=cleaned name=codecvt::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_vfunc_6(
    const Codecvt_401BF0* self, u64* pState, const char* first1, const char* last1,
    const char** mid1, u16* first2, u16* last2, u16** mid2)
{
    *mid1 = first1;
    *mid2 = first2;
    s32 ans = (*mid1 == last1) ? 0 : 1;
    s32 bytes;
    while (*mid1 != last1 && *mid2 != last2)
    {
        switch (bytes = Mbrtowc_1411593A8(*mid2, *mid1, static_cast<size_t>(last1 - *mid1), pState, &self->m_cvt))
        {
        case -2:
            *mid1 = last1;
            return ans;
        case -1:
            return 2;
        case 0:
            if (**mid2 == 0)
                bytes = static_cast<s32>(strlen(*mid1)) + 1;
            // fall through
        default:
            if (bytes == -3)
                bytes = 0;
            *mid1 += bytes;
            ++(*mid2);
            ans = 0;
            break;
        }
    }
    return ans;
}

// =============================================================================
// 0x1404028b0: codecvt_utf8_utf16::vfunc_9 (do_length) (189 B)
// Counts decoded UTF-16 code units available from a UTF-8 input range.
// =============================================================================
struct CodecvtUtf8_4028B0
{
    struct Vtbl
    {
        void* pad_00[6];
        s32 (*do_in)(CodecvtUtf8_4028B0*, u64* state, const char* first1, const char* last1,
            const char** mid1, u16* first2, u16* last2, u16** mid2); // +0x30
    }* vtbl;
};

// @decomp va=0x1404028b0 symbol=codecvt_utf8_utf16_vfunc_9 status=cleaned name=codecvt_utf8_utf16::vfunc_9 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_utf8_utf16_vfunc_9(
    CodecvtUtf8_4028B0* self, const u64* pState, const char* first1, const char* last1, size_t count)
{
    u64 state = *pState;
    size_t n = 0;
    while (n < count && first1 != last1)
    {
        const char* mid1;
        u16 ch;
        u16* mid2;
        switch (self->vtbl->do_in(self, &state, first1, last1, &mid1, &ch, &ch + 1, &mid2))
        {
        case 0:
            if (mid2 == &ch + 1)
                ++n;
            first1 = mid1;
            break;
        case 3:
            return static_cast<s32>(n + static_cast<size_t>(last1 - first1));
        default:
            return static_cast<s32>(n);
        }
    }
    return static_cast<s32>(n);
}

// =============================================================================
// 0x140401bf0: codecvt::vfunc_9 (do_length) (170 B)
// Counts wide characters decodable from a narrow multibyte range.
// =============================================================================
// @decomp va=0x140401bf0 symbol=codecvt_vfunc_9 status=cleaned name=codecvt::vfunc_9 subsys=rendering
extern "C" DECOMP_NOINLINE s32 codecvt_vfunc_9(
    const Codecvt_401BF0* self, const u64* pState, const char* first1, const char* last1, size_t count)
{
    s32 wchars = 0;
    const char* mid1 = first1;
    u64 mystate = *pState;
    for (; static_cast<size_t>(wchars) < count && mid1 != last1; )
    {
        s32 bytes;
        u16 ch;
        switch (bytes = Mbrtowc_1411593A8(&ch, mid1, static_cast<size_t>(last1 - mid1), &mystate, &self->m_cvt))
        {
        case -2:
            return wchars;
        case -1:
            return wchars;
        case 0:
            if (ch == 0)
                bytes = static_cast<s32>(strlen(mid1)) + 1;
            // fall through
        default:
            if (bytes == -3)
                bytes = 0;
            mid1 += bytes;
            ++wchars;
            break;
        }
    }
    return wchars;
}

// =============================================================================
// 0x140405d90: Gfx_ResetTargets_140405D90 (161 B)
// Clears render target slots and releases cached render target handles.
// =============================================================================
extern "C" void Gfx_ClearSlot_140411680(u32 idx, u32 zero);
extern "C" u16 g_rtHandle0_14D3F7F28;
extern "C" u16 g_rtHandle1_14D3F7F2A;
extern "C" u16 g_rtHandle2_14D3F7F2C;
extern "C" u16 g_rtHandle3_14D3F7F2E;
extern "C" u32 g_freedHandles_14D403070;
extern "C" void Handle_Free_140410F80(u16 handle, bool bClear);

// @decomp va=0x140405d90 symbol=Gfx_ResetTargets_140405D90 status=cleaned name=Gfx_ResetTargets_140405D90 subsys=rendering
extern "C" DECOMP_NOINLINE void Gfx_ResetTargets_140405D90()
{
    Gfx_ClearSlot_140411680(0x21, 0);
    Gfx_ClearSlot_140411680(0x26, 0);
    u16 h2 = g_rtHandle2_14D3F7F2C;
    u16 h1 = g_rtHandle1_14D3F7F2A;
    g_rtHandle0_14D3F7F28 = 0;
    if (h2 == h1)
    {
        h1 = 0;
        g_rtHandle1_14D3F7F2A = 0;
    }
    if (h2)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h2, true);
        h1 = g_rtHandle1_14D3F7F2A;
        g_rtHandle2_14D3F7F2C = 0;
    }
    if (h1)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h1, true);
        g_rtHandle1_14D3F7F2A = 0;
    }
    u16 h3 = g_rtHandle3_14D3F7F2E;
    if (h3)
    {
        ++g_freedHandles_14D403070;
        Handle_Free_140410F80(h3, true);
        g_rtHandle3_14D3F7F2E = 0;
    }
}

// =============================================================================
// 0x1404024e0: LocaleFacet_Dtor_1404024E0 (157 B)
// Destroys a locale facet holding an owned wide string and refcounted facet base.
// =============================================================================
struct FacetRef_4024E0Vtbl
{
    void* (*dtor)(void*, u32);
    void* pad;
    void* (*decref)(void*);
};

struct FacetRef_4024E0
{
    FacetRef_4024E0Vtbl* vtbl;
};

extern "C" void* g_localeFacetVtbl_14135FEA8[];
extern "C" void FacetSub_Dtor_1401E12A0(void*);
extern "C" void CrtFree_14117FCF0(void*, u64);
extern "C" __declspec(noreturn) void InvalidParam_1411BABF4();

static FORCEINLINE void AdjustVecAligned_4024E0(void*& ptr, u64& bytes)
{
    bytes += 0x27;
    const uintptr_t container = reinterpret_cast<uintptr_t*>(ptr)[-1];
    const uintptr_t back = reinterpret_cast<uintptr_t>(ptr) - container;
    if (back < 8 || back > 0x27)
    {
        InvalidParam_1411BABF4();
    }
    ptr = reinterpret_cast<void*>(container);
}

struct WStr_4024E0
{
    union
    {
        u16 buf[8];
        u16* ptr;
    };
    u64 size;
    u64 res;

    FORCEINLINE ~WStr_4024E0()
    {
        u64 r = res;
        if (r >= 8)
        {
            void* p = ptr;
            u64 bytes = 2 * r + 2;
            if (bytes >= 0x1000)
            {
                AdjustVecAligned_4024E0(p, bytes);
            }
            CrtFree_14117FCF0(p, bytes);
        }
        res = 7;
        size = 0;
        buf[0] = 0;
    }
};

struct LocaleFacetBase_4024E0
{
    void* vtbl;
    u8 pad[0x10];
    FacetRef_4024E0* ref;

    FORCEINLINE ~LocaleFacetBase_4024E0()
    {
        if (ref)
        {
            void* dead = ref->vtbl->decref(ref);
            if (dead)
            {
                static_cast<FacetRef_4024E0*>(dead)->vtbl->dtor(dead, 1);
            }
        }
    }
};

struct FacetSub_4024E0
{
    u8 data[0x20];

    FORCEINLINE ~FacetSub_4024E0()
    {
        FacetSub_Dtor_1401E12A0(data);
    }
};

struct LocaleFacetDtor_4024E0 : LocaleFacetBase_4024E0
{
    FacetSub_4024E0 sub;
    WStr_4024E0 str;
};

// @decomp va=0x1404024e0 symbol=LocaleFacet_Dtor_1404024E0 status=cleaned name=LocaleFacet_Dtor_1404024E0 subsys=rendering
extern "C" DECOMP_NOINLINE void LocaleFacet_Dtor_1404024E0(LocaleFacetDtor_4024E0* self)
{
    self->vtbl = g_localeFacetVtbl_14135FEA8;
    self->~LocaleFacetDtor_4024E0();
}

// =============================================================================
// 0x14042ac70: Shader_MatrixAngleDeg_14042AC70 (119 B)
// Extracts yaw angle in degrees from a rotation matrix using normalized atan2.
// =============================================================================
extern "C" f32 Vec_Atan2Norm_1402FE780(const __m128* pair);
extern "C" const f32 g_flt_1415BB2A0;
extern "C" const f32 g_flt_1415BBE38;
extern "C" const f32 g_flt_1415BBFF0;

// @decomp va=0x14042ac70 symbol=Shader_MatrixAngleDeg_14042AC70 status=cleaned name=Shader_MatrixAngleDeg_14042AC70 subsys=rendering
extern "C" DECOMP_NOINLINE f32 Shader_MatrixAngleDeg_14042AC70(const f32* mat)
{
    f32 m00 = mat[0];
    f32 m10 = mat[4];
    __m128 vec;
    if (m10 * m10 + m00 * m00 > g_flt_1415BB2A0)
    {
        vec = _mm_shuffle_ps(_mm_set_ss(m10), _mm_set_ss(m00), 0);
    }
    else
    {
        vec = _mm_shuffle_ps(_mm_set_ss(-mat[1]), _mm_set_ss(mat[5]), 0);
    }
    return Vec_Atan2Norm_1402FE780(&vec) * g_flt_1415BBE38 * g_flt_1415BBFF0;
}

// =============================================================================
// 0x140407cc0: Shader_ApplyIntParam_140407CC0 (115 B)
// Parses a non-negative integer shader parameter and forwards it to the target interface.
// =============================================================================
struct ShaderParamObj_407cc0
{
    u32 pad00;
    s32 type;          // +0x04
    u8 pad08[0x410];
    const char* name;  // +0x418
};

struct IStringTable_407cc0
{
    struct Vtbl
    {
        void* pad0[2];
        void (*Release)(IStringTable_407cc0*);       // +0x10
        void* pad1[9];
        void (*SetValue)(IStringTable_407cc0*, s32); // +0x60
    }* vtbl;
};

struct IMatSystem_407cc0
{
    struct Vtbl
    {
        void (*FindThing)(IMatSystem_407cc0*, const u8*, IStringTable_407cc0**); // +0x00
    }* vtbl;
};

extern "C" s32 Str_ToInt_1411ADD80(const char* s);
extern "C" IMatSystem_407cc0* g_pMatSys_14D3F7F08;
extern "C" const u8 g_guid_14135FE90[];

// @decomp va=0x140407cc0 symbol=Shader_ApplyIntParam_140407CC0 status=cleaned name=Shader_ApplyIntParam_140407CC0 subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_ApplyIntParam_140407CC0(ShaderParamObj_407cc0* self)
{
    if (self->type == 2 && Str_ToInt_1411ADD80(self->name) >= 0)
    {
        IStringTable_407cc0* obj;
        g_pMatSys_14D3F7F08->vtbl->FindThing(g_pMatSys_14D3F7F08, g_guid_14135FE90, &obj);
        const char* s = "";
        if (self->type > 1)
            s = self->name;
        obj->vtbl->SetValue(obj, Str_ToInt_1411ADD80(s));
        obj->vtbl->Release(obj);
    }
}

// =============================================================================
// 0x1403d17f0: CMatRenderContext::vfunc_27 (96 B)
// Computes byte pitch from the image format table and uploads a sub-texture region.
// =============================================================================
struct FormatDesc_3d17f0
{
    u64 pad00;
    u8 bytesPerPixel; // +0x08
    u8 pad09[6];
    u8 flags;         // +0x0f
};

extern "C" const FormatDesc_3d17f0 g_formatTable_141716900[];
extern "C" void RenderCtx_UploadSubTex_140404640(
    s32 a1, s32 a2, s32 a3, s32 a4,
    void* a5, s32 a6, s32 a7, u8 a8);

static FORCEINLINE s32 FormatBytesPerPixel_3d17f0(s32 fmt)
{
    s64 i = static_cast<s64>(fmt) + 1;
    const FormatDesc_3d17f0* tbl = g_formatTable_141716900;
    return (tbl[i].flags & 1) ? 0 : tbl[i].bytesPerPixel;
}

// @decomp va=0x1403d17f0 symbol=CMatRenderContext_vfunc_27 status=cleaned name=CMatRenderContext::vfunc_27 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_27(
    void* self, s32 a1, s32 a2, s32 a3,
    s32 a4, void* a5, s32 fmt, u8 a7)
{
    RenderCtx_UploadSubTex_140404640(a1, a2, a3, a4, a5, fmt, FormatBytesPerPixel_3d17f0(fmt) * a3, a7);
}
