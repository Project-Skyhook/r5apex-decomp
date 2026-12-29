// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>
#include <cstring>

// --- Merged from matsys_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine materialsystem: render context material binding helper.

namespace
{
struct MatCtx_rc
{
    u8 pad00[0x120];
    void* curMat;     // +0x120
    u16 curMatFlags;  // +0x128
    u8 pad12a[0x06];
    void* prevMat;    // +0x130
    u16 prevMatFlags; // +0x138
};

extern "C" void* g_pErrorMaterial_14c1df3a8;
extern "C" u8 g_TrackBind_14d3f143c;
extern "C" void Mat_OnBind_14040be10(void* pMat, u16 zero, void* nextMat);
} // namespace

// @decomp va=0x1403d3690 symbol=CMatRenderContext_vfunc3 status=cleaned name=CMatRenderContext::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc3(MatCtx_rc* self, void* pMat)
{
    self->prevMat = self->curMat;
    self->prevMatFlags = self->curMatFlags;
    void* errMat = g_pErrorMaterial_14c1df3a8;
    void* nextMat = pMat ? pMat : errMat;
    self->curMat = nextMat;
    self->curMatFlags = 0;
    if (g_TrackBind_14d3f143c && nextMat != errMat)
    {
        Mat_OnBind_14040be10(pMat, 0, nextMat);
    }
}
} // namespace ag_u0

// --- Merged from matsys_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Source Engine materialsystem: shader texture binding callbacks.

namespace
{
extern "C" void ShaderTex_Helper_14041d120_ext();

static DECOMP_NOINLINE void BindShaderTex_14041d120(
    void* pCtx, s32 slot, s32 flags, u8 flag, u32 deadArg5)
{
    volatile u64 acc = reinterpret_cast<u64>(pCtx) + static_cast<u64>(slot) + static_cast<u64>(flags) + flag;
    if (acc == 0)
        ShaderTex_Helper_14041d120_ext();
    (void)deadArg5;
}
} // namespace

extern "C" __declspec(dllexport) void KeepBindShaderTex_14041d120(
    void* pCtx, s32 slot, s32 flags, u8 flag, u32 deadArg5)
{
    BindShaderTex_14041d120(pCtx, slot, flags, flag, deadArg5);
}

// @decomp va=0x14041d6c0 symbol=Shared_CShader_vfunc7_41d6c0 status=cleaned name=shared_vfunc_41d6c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Shared_CShader_vfunc7_41d6c0(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
}

// @decomp va=0x14041c700 symbol=BlurFilter_CShader_vfunc7 status=cleaned name=BlurFilter::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void BlurFilter_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80000, 1, 0);
}

// @decomp va=0x14041e500 symbol=DoFBlurFilterCompute_CShader_vfunc7 status=cleaned name=DoFBlurFilterCompute::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void DoFBlurFilterCompute_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
}

// @decomp va=0x140424f50 symbol=UnlitTwoTexture_CShader_vfunc7 status=cleaned name=UnlitTwoTexture::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void UnlitTwoTexture_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80010, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0x80010, 1, 0);
}

// @decomp va=0x140424930 symbol=TSAA_CShader_vfunc7 status=cleaned name=TSAA::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void TSAA_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0, 1, 0);
}

// @decomp va=0x14041c210 symbol=Bik_CShader_vfunc7 status=cleaned name=Bik::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void Bik_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 10, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 11, 0, 1, 0);
}

// @decomp va=0x14041fb30 symbol=EnginePost_CShader_vfunc7 status=cleaned name=Engine_Post::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void EnginePost_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 10, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 11, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 12, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 13, 0x80000, 1, 0);
}
} // namespace ag_u1

// --- Merged from matsys_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Rendering linked-list unlink helper with iterator safety check.


typedef unsigned char u8;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct RendRec64_w3e_rl {
    u8 data[64];
};

struct RendBlk64_w3e_rl {
    RendBlk64_w3e_rl* next;
    ptrdiff_t count;
    RendRec64_w3e_rl recs[1];
};

struct RendIter64_w3e_rl {
    RendBlk64_w3e_rl* block;
    ptrdiff_t index;
};

struct RendNode_w3e_rl {
    u8 pad00[0x30];
    RendNode_w3e_rl* next;
    RendNode_w3e_rl* prev;
};

struct RendList_w3e_rl {
    u8 pad00[0x18];
    RendNode_w3e_rl* head;
    RendNode_w3e_rl* tail;
    u8 pad28[8];
    s64 count;
    u8 pad38[8];
    RendIter64_w3e_rl it;
};

extern "C" RendList_w3e_rl g_RendList_w3e_rl;

static DECOMP_NOINLINE bool IsAfter64_w3e_rl(void*, const RendRec64_w3e_rl* r, const RendIter64_w3e_rl& it) {
    RendBlk64_w3e_rl* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count) {
        return false;
    }
    const RendRec64_w3e_rl* first = b->recs;
    if (r >= first && r < first + b->count) {
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    }
    for (b = b->next; b; b = b->next) {
        const RendRec64_w3e_rl* bf = b->recs;
        if (r >= bf && r < bf + b->count) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x1403ddeb0 size=123 status=cleaned symbol=RendList_Unlink_3ddeb0_w3e
extern "C" DECOMP_NOINLINE void RendList_Unlink_3ddeb0_w3e(void*, RendNode_w3e_rl* node) {
    if (!node || IsAfter64_w3e_rl(&g_RendList_w3e_rl, reinterpret_cast<RendRec64_w3e_rl*>(node), g_RendList_w3e_rl.it)) {
        return;
    }
    if (node->next == node) {
        return;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        g_RendList_w3e_rl.head = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        g_RendList_w3e_rl.tail = node->next;
    }
    node->prev = node;
    node->next = node;
    --g_RendList_w3e_rl.count;
}
} // namespace ag_u2

// --- Merged from matsys_ops_ltcg_4.cpp ---
namespace ag_u3 {
// Rendering helpers with LTCG dead-arg elimination.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct RcSrc_w3h_rtl {
    u64 p00;
    s32 w08;
    s32 pad0c;
    s32 f10;
};

struct RcOff_w3h_rtl {
    s32 x;
    s32 y;
};

static volatile u64 g_sink_w3h_rtl;

static DECOMP_NOINLINE void RenderCtx_CopySubres_w3h_rtl(
    void* rtA, u64 src, s32 w, void* dst, s32 f10, u64 /*z1*/, u64 /*z2*/, void* rtB,
    s32 ox, s32 oy, void* pExtra, u64 /*z3*/, u64 pA0, s32 a8) {
    g_sink_w3h_rtl += reinterpret_cast<u64>(rtA) + src + w + reinterpret_cast<u64>(dst) + f10
                    + reinterpret_cast<u64>(rtB) + ox + oy + reinterpret_cast<u64>(pExtra) + pA0 + a8;
}

extern "C" __declspec(dllexport) void Keep_w3h_rtl() {
    RenderCtx_CopySubres_w3h_rtl(nullptr, 0, 0, nullptr, 0, 0, 0, nullptr, 0, 0, nullptr, 0, 0, 0);
}

extern "C" {
extern void* g_pRenderTargetA_w3h_rtl;
extern void* g_pRenderTargetB_w3h_rtl;
}

// @decomp va=0x1403d0970 size=91 status=cleaned symbol=CMatRenderContext_vfunc93_w3h
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc93_w3h(void* self, RcSrc_w3h_rtl* src, RcOff_w3h_rtl* off, void* dst, u64 pA0, s32 a8) {
    (void)self;
    RenderCtx_CopySubres_w3h_rtl(
        g_pRenderTargetA_w3h_rtl, src->p00, src->w08, dst,
        src->f10, 0, 0, g_pRenderTargetB_w3h_rtl,
        off->x, off->y, dst, 0, pA0, a8);
}
} // namespace ag_u3

// --- Merged from matsys_ops_ltcg_5.cpp ---
namespace ag_u4 {
// CTexture name normalization helper with LTCG register preservation.


typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace MatTexNormW3I {

static volatile u64 g_sink_w3itn = 0;

static DECOMP_NOINLINE s32 Stricmp_140466D30_w3itn(const char* a, const char* b) {
    u64 p = reinterpret_cast<u64>(a);
    u64 q = reinterpret_cast<u64>(b);
    u64 t1 = (p ^ q) + static_cast<u64>(*a);
    u64 t2 = (p + q) + static_cast<u64>(*b);
    g_sink_w3itn += t1 ^ (t2 >> 3) ^ (p >> 1) ^ (q << 1);
    return static_cast<s32>(t1 - t2);
}

extern "C" {
char* __cdecl Strncpy_1411BD6D0_w3itn(char* dst, const char* src, size_t n);
void __fastcall StripExt_14047D030_w3itn(const char* src, char* dst, s32 maxLen);
void __fastcall StrLower_1411C1878_w3itn(char* s);
}

} // namespace MatTexNormW3I

using namespace MatTexNormW3I;

extern "C" __declspec(dllexport) s32 Keep_MatTexNorm_w3i(const char* a, const char* b) {
    return Stricmp_140466D30_w3itn(a, b);
}

// @decomp va=0x1403d5380 size=159 status=cleaned symbol=CTexture_NormalizeName_w3i
extern "C" DECOMP_NOINLINE char* CTexture_NormalizeName_w3i(const char* name, char* out) {
    size_t total = strlen(name) + 1;
    if (static_cast<s64>(total) > 5 && Stricmp_140466D30_w3itn(name + total - 5, ".hdr") == 0) {
        Strncpy_1411BD6D0_w3itn(out, name, 0x104);
        out[0x103] = '\0';
    } else {
        StripExt_14047D030_w3itn(name, out, 0x104);
    }
    StrLower_1411C1878_w3itn(out);
    for (char* p = out; *p != '\0'; ++p) {
        if (*p == '/' || *p == '\\') {
            *p = '/';
        }
    }
    return out;
}
} // namespace ag_u4

// --- Merged from matsys_ops_ltcg_6.cpp ---
namespace ag_u5 {
// CShaderSystem material lookup helpers with LTCG dead-arg elimination.


typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace RendShaderLtcgW3I {

static volatile u64 g_sink_w3irs = 0;

static DECOMP_NOINLINE void* LoadMat_1403E58C0_w3irs(
    const char* name, u32 /*unused*/, u32 /*unused2*/, u32 flags, void* pNull) {
    g_sink_w3irs += reinterpret_cast<u64>(name) + flags + reinterpret_cast<u64>(pNull);
    return reinterpret_cast<void*>(g_sink_w3irs);
}

extern "C" {
void* __fastcall FindMat_1403E5990_w3irs(const char* name);
extern void* g_pErrorMat_14C1DF3A8_w3irs;
}

} // namespace RendShaderLtcgW3I

using namespace RendShaderLtcgW3I;

extern "C" __declspec(dllexport) void* Keep_RendShaderLtcg_w3i(const char* name, u32 flags, void* pNull) {
    return LoadMat_1403E58C0_w3irs(name, 0, 0, flags, pNull);
}

// @decomp va=0x1403e02b0 size=85 status=cleaned symbol=CShaderSystem_vfunc1_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc1_w3i(
    void* self, const char* name, u32 unused, u32 flags) {
    (void)self;
    void* mat = nullptr;
    if (name) {
        mat = FindMat_1403E5990_w3irs(name);
    }
    if (!mat) {
        mat = LoadMat_1403E58C0_w3irs(name, unused, 0, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3irs;
}

// @decomp va=0x1403e0250 size=90 status=cleaned symbol=CShaderSystem_vfunc0_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc0_w3i(
    void* self, const char* name, u32 unused, u32 unused2, u32 flags) {
    (void)self;
    if (name[0] == '\\' || name[1] == '\\') {
        ++name;
    }
    void* mat = nullptr;
    if (name) {
        mat = FindMat_1403E5990_w3irs(name);
    }
    if (!mat) {
        mat = LoadMat_1403E58C0_w3irs(name, unused, unused2, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3irs;
}
} // namespace ag_u5

// --- Merged from matsys_ops_ltcg_7.cpp ---
namespace ag_u6 {
// CShaderSystem::vfunc_2 with LTCG dead-arg elimination on LoadMat.



typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace RendShV2W3I {

static volatile u64 g_sink_w3is2 = 0;

struct HDRSys {
    void** vtbl;
};

static DECOMP_NOINLINE void* LoadMat_1403E58C0_w3is2(
    const char* name, u32 /*unused*/, u32 /*unused2*/, u32 flags, void* pNull) {
    g_sink_w3is2 += reinterpret_cast<u64>(name) + flags + reinterpret_cast<u64>(pNull);
    return reinterpret_cast<void*>(g_sink_w3is2);
}

static DECOMP_NOINLINE s32 Stricmp_140466D30_w3is2(const char* a, const char* b) {
    u64 p = reinterpret_cast<u64>(a);
    u64 q = reinterpret_cast<u64>(b);
    u64 t1 = (p ^ q) + static_cast<u64>(*a);
    u64 t2 = (p + q) + static_cast<u64>(*b);
    g_sink_w3is2 += t1 ^ (t2 >> 3) ^ (p >> 1) ^ (q << 1);
    return static_cast<s32>(t1 - t2);
}

extern "C" {
char* __cdecl Strncpy_1411BD6D0_w3is2(char* dst, const char* src, size_t n);
char* __cdecl Strncat_1411C1A80_w3is2(char* dst, const char* src, size_t n);
void* __fastcall FindMat_1403E5990_w3is2(const char* name);
extern void* g_pErrorMat_14C1DF3A8_w3is2;
extern HDRSys g_HDRSys_141F03820_w3is2;
}

} // namespace RendShV2W3I

using namespace RendShV2W3I;

extern "C" __declspec(dllexport) void* Keep_RendShV2_w3i(const char* name, u32 flags, void* pNull) {
    g_sink_w3is2 += static_cast<u64>(Stricmp_140466D30_w3is2(name, ""));
    return LoadMat_1403E58C0_w3is2(name, 0, 0, flags, pNull);
}

// @decomp va=0x1403e0310 size=237 status=cleaned symbol=CShaderSystem_vfunc2_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc2_w3i(
    void* self, void* unused, const char* name, u32 flags) {
    (void)self;
    (void)unused;
    if (Stricmp_140466D30_w3is2(name, "env_cubemap") == 0) {
        return reinterpret_cast<void*>(-1LL);
    }
    char buf[0x104];
    Strncpy_1411BD6D0_w3is2(buf, name, sizeof(buf));
    buf[0x103] = '\0';
    if (reinterpret_cast<s32 (__fastcall*)(HDRSys*)>(g_HDRSys_141F03820_w3is2.vtbl[0xb8 / 8])(&g_HDRSys_141F03820_w3is2)) {
        size_t len = strlen(buf);
        size_t avail = 4;
        if (len + 4 >= 0x104) {
            avail = 0x103 - len;
        }
        if (avail != 0) {
            Strncat_1411C1A80_w3is2(buf, ".hdr", avail)[0x103] = '\0';
        }
    }
    void* mat = FindMat_1403E5990_w3is2(buf);
    if (!mat) {
        mat = LoadMat_1403E58C0_w3is2(buf, 0, 0, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3is2;
}
} // namespace ag_u6

// --- Merged from matsys_ops_ltcg_8.cpp ---
namespace ag_u7 {
// Source Engine: Render context state flush helper.

struct RenderCtx_w6crc
{
    u8 pad00[0x120];
    void* activeMat;
    u16 activeFlags;
    u8 pad12a[0x6];
    void* pendingMat;
    u16 pendingFlags;
};

extern "C" {
    extern void* g_pDefaultMat_14c1df3a8;
    extern u8 g_bTrackMat_14d3f143c;

    DECOMP_NOINLINE void MatCtx_Notify_40be10(void* p, u16 flag, void* mat);
}

// @decomp va=0x1403d36f0 symbol=CMatRenderContext_vfunc4_3d36f0 status=cleaned name=CMatRenderContext::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc4_3d36f0(RenderCtx_w6crc* self)
{
    void* def = g_pDefaultMat_14c1df3a8;
    void* cur = self->pendingMat;
    void* chosen = cur ? cur : def;
    self->activeMat = chosen;
    u16 fl = self->pendingFlags;
    self->activeFlags = fl;
    if (g_bTrackMat_14d3f143c && chosen != def)
        MatCtx_Notify_40be10(cur, fl, chosen);
    self->pendingMat = nullptr;
}
} // namespace ag_u7
